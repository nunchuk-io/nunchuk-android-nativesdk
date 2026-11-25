#include <jni.h>
#include <string>
#include <utility>
#include <vector>
#include <nunchuk.h>

#include "deserializer.h"
#include "nunchukprovider.h"
#include "serializer.h"
#include "string-wrapper.h"

using namespace nunchuk;

// Satochip: libnunchuk calls the app's Kotlin `SatochipCard` (which talks to the card through
// Satochip-Java) synchronously on this thread while the JNI call runs, same as nfc.cpp.
namespace {

using Bytes = std::vector<unsigned char>;

// Like nfc.cpp: turn a pending Java exception into a C++ exception carrying its message.
void throwIfJavaException(JNIEnv *env) {
    jthrowable ex = env->ExceptionOccurred();
    if (ex == nullptr) return;
    env->ExceptionClear();
    jclass throwable = env->FindClass("java/lang/Throwable");
    auto msg = (jstring) env->CallObjectMethod(
            ex, env->GetMethodID(throwable, "toString", "()Ljava/lang/String;"));
    if (env->ExceptionCheck()) { env->ExceptionClear(); msg = nullptr; }
    std::string message = msg ? StringWrapper(env, msg) : StringWrapper("Satochip card error");
    env->DeleteLocalRef(msg);
    env->DeleteLocalRef(throwable);
    env->DeleteLocalRef(ex);
    throw std::runtime_error(message);
}

jbyteArray toJ(JNIEnv *env, const Bytes &bytes) {
    jbyteArray array = env->NewByteArray((jsize) bytes.size());
    env->SetByteArrayRegion(array, 0, (jsize) bytes.size(), (const jbyte *) bytes.data());
    return array;
}

Bytes fromJ(JNIEnv *env, jbyteArray array) {
    if (array == nullptr) throw std::runtime_error("Satochip card returned null");
    jsize len = env->GetArrayLength(array);
    Bytes out(len);
    env->GetByteArrayRegion(array, 0, len, (jbyte *) out.data());
    env->DeleteLocalRef(array);
    return out;
}

std::vector<Bytes> fromJ(JNIEnv *env, jobjectArray arrays) {
    if (arrays == nullptr) throw std::runtime_error("Satochip card returned null");
    std::vector<Bytes> out;
    for (jsize i = 0; i < env->GetArrayLength(arrays); ++i) {
        out.push_back(fromJ(env, (jbyteArray) env->GetObjectArrayElement(arrays, i)));
    }
    env->DeleteLocalRef(arrays);
    return out;
}

jmethodID method(JNIEnv *env, jobject obj, const char *name, const char *sig) {
    jclass clazz = env->GetObjectClass(obj);
    jmethodID id = env->GetMethodID(clazz, name, sig);
    env->DeleteLocalRef(clazz);
    if (id == nullptr) throwIfJavaException(env);  // NoSuchMethodError -> C++ exception
    return id;
}

CardBip32GetExtendedKeyFn getExtendedKey(JNIEnv *env, jobject card) {
    return [=](const std::string &path) {
        jstring jPath = env->NewStringUTF(path.c_str());
        auto result = env->CallObjectMethod(
                card, method(env, card, "getExtendedKey", "(Ljava/lang/String;)[[B"), jPath);
        env->DeleteLocalRef(jPath);
        throwIfJavaException(env);
        return fromJ(env, (jobjectArray) result);
    };
}

CardSignTransactionHashFn signTransactionHash(JNIEnv *env, jobject card) {
    return [=](unsigned char key, const Bytes &hash) {
        jbyteArray jHash = toJ(env, hash);
        auto result = env->CallObjectMethod(
                card, method(env, card, "signTransactionHash", "(I[B)[B"), (jint) key, jHash);
        env->DeleteLocalRef(jHash);
        throwIfJavaException(env);
        return fromJ(env, (jbyteArray) result);
    };
}

CardBip32ImportSeedFn importSeed(JNIEnv *env, jobject card) {
    return [=](const Bytes &seed) {
        jbyteArray jSeed = toJ(env, seed);
        env->CallVoidMethod(card, method(env, card, "importSeed", "([B)V"), jSeed);
        env->DeleteLocalRef(jSeed);
        throwIfJavaException(env);
    };
}

std::function<bool(int)> progress(JNIEnv *env, jobject listener);

SatochipSignPsbtParams signParams(JNIEnv *env, jobject card, jobject listener) {
    SatochipSignPsbtParams p;
    p.cardBip32GetExtendedKeyFn = getExtendedKey(env, card);
    p.cardSignTransactionHashFn = signTransactionHash(env, card);
    p.cardTaprootTweakPrivateKeyFn = [=](int key, const Bytes &tweak, bool bypass) {
        jbyteArray jTweak = toJ(env, tweak);
        auto result = env->CallObjectMethod(
                card, method(env, card, "taprootTweakPrivateKey", "(I[BZ)[B"), (jint) key, jTweak,
                (jboolean) bypass);
        env->DeleteLocalRef(jTweak);
        throwIfJavaException(env);
        return fromJ(env, (jbyteArray) result);
    };
    p.cardSignSchnorrHashFn = [=](const Bytes &hash) {
        jbyteArray jHash = toJ(env, hash);
        auto result = env->CallObjectMethod(card, method(env, card, "signSchnorrHash", "([B)[B"), jHash);
        env->DeleteLocalRef(jHash);
        throwIfJavaException(env);
        return fromJ(env, (jbyteArray) result);
    };
    p.cardMusig2GenerateNonceFn = [=](int key, const Bytes &aggpk, const Bytes &msg, const Bytes &extra) {
        jbyteArray a = toJ(env, aggpk), m = toJ(env, msg), e = toJ(env, extra);
        auto result = env->CallObjectMethod(
                card, method(env, card, "musig2GenerateNonce", "(I[B[B[B)[[B"), (jint) key, a, m, e);
        env->DeleteLocalRef(a);
        env->DeleteLocalRef(m);
        env->DeleteLocalRef(e);
        throwIfJavaException(env);
        return fromJ(env, (jobjectArray) result);
    };
    p.cardMusig2SignFn = [=](int key, const Bytes &secnonce, const Bytes &b, const Bytes &ea,
                             bool evenY, bool ggacc) {
        jbyteArray n = toJ(env, secnonce), jb = toJ(env, b), jea = toJ(env, ea);
        auto result = env->CallObjectMethod(
                card, method(env, card, "musig2Sign", "(I[B[B[BZZ)[B"), (jint) key, n, jb, jea,
                (jboolean) evenY, (jboolean) ggacc);
        env->DeleteLocalRef(n);
        env->DeleteLocalRef(jb);
        env->DeleteLocalRef(jea);
        throwIfJavaException(env);
        return fromJ(env, (jbyteArray) result);
    };
    // Notification only: a listener error must not abort signing (a MuSig2 nonce may be consumed).
    p.progress = [=](int percent) {
        if (listener == nullptr) return;
        env->CallBooleanMethod(listener, method(env, listener, "onProgress", "(I)Z"), (jint) percent);
        if (env->ExceptionCheck()) env->ExceptionClear();
    };
    return p;
}

std::function<bool(int)> progress(JNIEnv *env, jobject listener) {
    return [=](int percent) {
        if (listener == nullptr) return true;
        jboolean ok = env->CallBooleanMethod(
                listener, method(env, listener, "onProgress", "(I)Z"), (jint) percent);
        throwIfJavaException(env);
        return ok == JNI_TRUE;
    };
}

template<typename F>
auto run(JNIEnv *env, decltype(std::declval<F>()()) fallback, F &&body) {
    try {
        return body();
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return fallback;
}

}  // namespace

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_satochipGetMasterFingerprint(
        JNIEnv *env, jobject thiz, jobject card) {
    return run(env, (jstring) nullptr, [&] {
        return env->NewStringUTF(SatochipGetMasterFingerprint(getExtendedKey(env, card)).c_str());
    });
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_satochipGetXpub(
        JNIEnv *env, jobject thiz, jobject card, jstring path, jboolean is_testnet,
        jboolean supports_taproot, jboolean supports_taproot_multisig) {
    return run(env, (jstring) nullptr, [&] {
        auto xpub = SatochipGetXpub(getExtendedKey(env, card), StringWrapper(env, path),
                                    is_testnet, supports_taproot, supports_taproot_multisig);
        return env->NewStringUTF(xpub.c_str());
    });
}

extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_satochipImportSeedFromMnemonic(
        JNIEnv *env, jobject thiz, jobject card, jstring mnemonic, jstring passphrase) {
    run(env, false, [&] {
        SatochipImportSeedFromMnemonic(importSeed(env, card), StringWrapper(env, mnemonic),
                                       StringWrapper(env, passphrase));
        return true;
    });
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createSatochipMasterSigner(
        JNIEnv *env, jobject thiz, jobject card, jstring name, jobject listener,
        jboolean supports_taproot, jboolean supports_taproot_multisig) {
    return run(env, (jobject) nullptr, [&] {
        auto signer = NunchukProvider::get()->nu->CreateSatochipMasterSigner(
                getExtendedKey(env, card), StringWrapper(env, name), progress(env, listener),
                supports_taproot, supports_taproot_multisig);
        return Deserializer::convert2JMasterSigner(env, signer);
    });
}

extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_cacheSatochipMasterSignerXPub(
        JNIEnv *env, jobject thiz, jobject card, jstring master_signer_id, jobject listener,
        jboolean supports_taproot, jboolean supports_taproot_multisig) {
    run(env, false, [&] {
        NunchukProvider::get()->nu->CacheSatochipMasterSignerXPub(
                getExtendedKey(env, card), StringWrapper(env, master_signer_id),
                progress(env, listener), supports_taproot, supports_taproot_multisig);
        return true;
    });
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSignerFromSatochipMasterSigner(
        JNIEnv *env, jobject thiz, jobject card, jstring master_signer_id, jstring path,
        jboolean supports_taproot, jboolean supports_taproot_multisig) {
    return run(env, (jobject) nullptr, [&] {
        auto signer = NunchukProvider::get()->nu->GetSignerFromSatochipMasterSigner(
                getExtendedKey(env, card), StringWrapper(env, master_signer_id),
                StringWrapper(env, path), supports_taproot, supports_taproot_multisig);
        return Deserializer::convert2JSigner(env, signer);
    });
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSignerFromSatochipMasterSignerByIndex(
        JNIEnv *env, jobject thiz, jobject card, jstring master_signer_id, jint wallet_type,
        jint address_type, jint index, jboolean supports_taproot,
        jboolean supports_taproot_multisig) {
    return run(env, (jobject) nullptr, [&] {
        auto signer = NunchukProvider::get()->nu->GetSignerFromSatochipMasterSigner(
                getExtendedKey(env, card), StringWrapper(env, master_signer_id),
                Serializer::convert2CWalletType(wallet_type),
                Serializer::convert2CAddressType(address_type), index, supports_taproot,
                supports_taproot_multisig);
        return Deserializer::convert2JSigner(env, signer);
    });
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_signSatochipMessage(
        JNIEnv *env, jobject thiz, jobject card, jobject signer, jstring message) {
    return run(env, (jstring) nullptr, [&] {
        auto signature = NunchukProvider::get()->nu->SignSatochipMessage(
                getExtendedKey(env, card), signTransactionHash(env, card),
                Serializer::convert2CSigner(env, signer), StringWrapper(env, message));
        return env->NewStringUTF(signature.c_str());
    });
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_signSatochipTransaction(
        JNIEnv *env, jobject thiz, jobject card, jstring wallet_id, jstring tx_id, jobject listener) {
    return run(env, (jobject) nullptr, [&] {
        auto tx = NunchukProvider::get()->nu->SignSatochipTransaction(
                signParams(env, card, listener), StringWrapper(env, wallet_id),
                StringWrapper(env, tx_id));
        return Deserializer::convert2JTransaction(env, tx);
    });
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_signSatochipPsbt(
        JNIEnv *env, jobject thiz, jobject card, jobject wallet, jstring psbt, jobject listener) {
    return run(env, (jstring) nullptr, [&] {
        auto signedPsbt = NunchukProvider::get()->nu->SignSatochipTransaction(
                signParams(env, card, listener), Serializer::convert2CWallet(env, wallet),
                StringWrapper(env, psbt));
        return env->NewStringUTF(signedPsbt.c_str());
    });
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_generateHealthCheckMessage(
        JNIEnv *env, jobject thiz) {
    return run(env, (jstring) nullptr, [&] {
        return env->NewStringUTF(Utils::GenerateHealthCheckMessage().c_str());
    });
}
