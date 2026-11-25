#include <cstring>
#include <jni.h>
#include <syslog.h>
#include <nunchuk.h>
#include "nunchukprovider.h"
#include "serializer.h"
#include "deserializer.h"
#include "initializer.h"
#include "string-wrapper.h"
#include "utils/rfc2440.hpp"
#include "utils/trezor.hpp"

using namespace nunchuk;

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_valueFromAmount(
        JNIEnv *env,
        jobject thiz,
        jobject amount
) {
    try {
        Amount _amount = Serializer::convert2CAmount(env, amount);
        auto value = Utils::ValueFromAmount(_amount);
        return env->NewStringUTF(value.c_str());
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] valueFromAmount error::%s", e.what());
        Deserializer::convert2JException(env, e);
        env->ExceptionOccurred();
        return env->NewStringUTF("");
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        env->ExceptionOccurred();
        return env->NewStringUTF("");
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_isValidAddress(
        JNIEnv *env,
        jobject thiz,
        jstring address
) {
    try {
        return Utils::IsValidAddress(StringWrapper(env, address));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        env->ExceptionOccurred();
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        env->ExceptionOccurred();
        return JNI_FALSE;
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_isSilentPaymentAddress(
        JNIEnv *env,
        jobject thiz,
        jstring address
) {
    try {
        return Utils::IsSilentPaymentAddress(StringWrapper(env, address));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        env->ExceptionOccurred();
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        env->ExceptionOccurred();
        return JNI_FALSE;
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_isLiquidAddress(
        JNIEnv *env,
        jobject thiz,
        jstring address
) {
    try {
        return Utils::IsLiquidAddress(StringWrapper(env, address));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        env->ExceptionOccurred();
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        env->ExceptionOccurred();
        return JNI_FALSE;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getDevices(
        JNIEnv *env,
        jobject thiz
) {
    auto devices = NunchukProvider::get()->nu->GetDevices();
    return Deserializer::convert2JDevices(env, devices);
}

extern "C"
JNIEXPORT jint JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getChainTip(
        JNIEnv *env,
        jobject thiz,
        jboolean liquid
) {
    try {
        return NunchukProvider::get()->nu->GetChainTip(static_cast<bool>(liquid));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        env->ExceptionOccurred();
        return -1;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        env->ExceptionOccurred();
        return -1;
    }
}


extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_isValidDerivationPath(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring path) {
    try {
        return Utils::IsValidDerivationPath(StringWrapper(env, path));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createRequestToken(JNIEnv *env, jobject thiz,
                                                                        jstring signature,
                                                                        jstring fingerprint) {
    try {
        auto token = Utils::CreateRequestToken(StringWrapper(env, signature),
                                               StringWrapper(env, fingerprint));
        return env->NewStringUTF(token.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getHealthCheckMessage(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring body) {
    try {
        auto messages_to_sign = Utils::GetHealthCheckMessage(StringWrapper(env, body));
        return env->NewStringUTF(messages_to_sign.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getHealthCheckDummyTxMessage(JNIEnv *env,
                                                                                  jobject thiz,
                                                                                  jstring wallet_id,
                                                                                  jstring body) {
    try {
        auto wallet = NunchukProvider::get()->nu->GetWallet(
                StringWrapper(env, wallet_id)
        );
        std::string tx_to_sign = Utils::GetHealthCheckDummyTx(wallet, StringWrapper(env,
                                                                                    body)); // user_data in json string
        return env->NewStringUTF(tx_to_sign.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getDummyTx(JNIEnv *env, jobject thiz,
                                                                jstring wallet_id,
                                                                jstring message) {
    try {
        auto wallet = NunchukProvider::get()->nu->GetWallet(
                StringWrapper(env, wallet_id)
        );
        auto tx = Utils::DecodeDummyTx(wallet, StringWrapper(env, message));
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportKeystoneDummyTransaction(JNIEnv *env,
                                                                                    jobject thiz,
                                                                                    jstring tx_to_sign,
                                                                                    jint density) {
    try {
        auto qrs = Utils::ExportKeystoneTransaction(StringWrapper(env, tx_to_sign), density);
        return Deserializer::convert2JListString(env, qrs);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_parseKeystoneDummyTransaction(JNIEnv *env,
                                                                                   jobject thiz,
                                                                                   jobject qrs) {
    try {
        std::string psbt = Utils::ParseKeystoneTransaction(
                Serializer::convert2CListString(env, qrs));
        return env->NewStringUTF(psbt.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getDummyTransactionSignature(JNIEnv *env,
                                                                                  jobject thiz,
                                                                                  jobject signer,
                                                                                  jstring psbt) {
    try {
        auto singleSigner = Serializer::convert2CSigner(env, signer);
        auto signature = Utils::GetPartialSignature(singleSigner, StringWrapper(env, psbt));
        return env->NewStringUTF(signature.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getDummyTxByByteArray(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring wallet_id,
                                                                           jbyteArray file_data) {
    try {
        auto first = env->GetByteArrayElements(file_data, nullptr);
        auto len = env->GetArrayLength(file_data);
        std::string psbt = std::string(first, first + len);
        env->ReleaseByteArrayElements(file_data, first, JNI_ABORT);
        auto wallet = NunchukProvider::get()->nu->GetWallet(
                StringWrapper(env, wallet_id)
        );
        auto tx = Utils::DecodeDummyTx(wallet, psbt);
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jdouble JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_analyzeQr(JNIEnv *env, jobject thiz,
                                                               jobject qrs) {
    try {
        return Utils::AnalyzeQR(
                Serializer::convert2CListString(env, qrs)).estimated_percent_complete;
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return 0.0;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return 0.0;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_hashSHA256(JNIEnv *env, jobject thiz,
                                                                jstring data) {
    try {
        std::string hashedData = Utils::SHA256(StringWrapper(env, data));
        return env->NewStringUTF(hashedData.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jint JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getIndexFromPath(JNIEnv *env, jobject thiz,
                                                                      jstring path) {
    try {
        return Utils::GetIndexFromPath(StringWrapper(env, path));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return -1;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return -1;
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSignInDummyTx(JNIEnv *env, jobject thiz,
                                                                      jstring psbt) {
    try {
        std::string psbt_str = StringWrapper(env, psbt);
        Wallet wallet(false);
        try {
            wallet = Utils::ParseWalletDescriptor(psbt_str);
        } catch (...) {
            // Fall back to Wallet(false) if ParseWalletDescriptor fails
        }
        auto tx = Utils::DecodeDummyTx(wallet, psbt_str);
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSignInHealthCheckDummyTxMessage(JNIEnv *env,
                                                                                        jobject thiz,
                                                                                        jstring body) {
    try {
        std::string tx_to_sign = Utils::GetHealthCheckDummyTx(Wallet(false), StringWrapper(env,
                                                                                           body)); // user_data in json string
        return env->NewStringUTF(tx_to_sign.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSignInDummyTxByByteArray(JNIEnv *env,
                                                                                 jobject thiz,
                                                                                 jbyteArray file_data) {
    try {
        auto first = env->GetByteArrayElements(file_data, nullptr);
        auto len = env->GetArrayLength(file_data);
        std::string psbt = std::string(first, first + len);
        env->ReleaseByteArrayElements(file_data, first, JNI_ABORT);
        Wallet wallet(false);
        try {
            wallet = Utils::ParseWalletDescriptor(psbt);
        } catch (...) {
            // Fall back to Wallet(false) if ParseWalletDescriptor fails
        }
        auto tx = Utils::DecodeDummyTx(wallet, psbt);
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
    return nullptr;
}
extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_isValidXPrv(JNIEnv *env, jobject thiz,
                                                                 jstring xprv) {
    try {
        return Utils::IsValidXPrv(StringWrapper(env, xprv));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}
extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_isDefaultBip32Path(JNIEnv *env, jobject thiz,
                                                                        jstring path,
                                                                        jint address_type,
                                                                        jint wallet_type) {
    try {
        return Utils::IsDefaultBip32Path(
                StringWrapper(env, path),
                Serializer::convert2CAddressType(address_type),
                Serializer::convert2CWalletType(wallet_type)
        );
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getBip32Path(JNIEnv *env, jobject thiz,
                                                                  jint wallet_type,
                                                                  jint address_type,
                                                                  jint index) {
    try {
        return env->NewStringUTF(Utils::GetBip32Path(
                Serializer::convert2CWalletType(wallet_type),
                Serializer::convert2CAddressType(address_type),
                index
        ).c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorGetPublicKey(JNIEnv *env, jobject thiz,
                                                                         jint wallet_type,
                                                                         jint address_type,
                                                                         jint index) {
    try {
        return env->NewStringUTF(Utils::TrezorGetPublicKey(
                Serializer::convert2CWalletType(wallet_type),
                Serializer::convert2CAddressType(address_type),
                index
        ).c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorParsePublicKeyResponse(
        JNIEnv *env,
        jobject thiz,
        jstring response) {
    try {
        auto signer = Utils::TrezorParsePublicKeyResponse(StringWrapper(env, response));
        return Deserializer::convert2JSigner(env, signer);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorSignTransaction(
        JNIEnv *env,
        jobject thiz,
        jobject wallet,
        jstring psbt,
        jstring xfp) {
    try {
        auto signedPsbt = Utils::TrezorSignTransaction(
                Serializer::convert2CWallet(env, wallet),
                StringWrapper(env, psbt),
                StringWrapper(env, xfp));
        return env->NewStringUTF(signedPsbt.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorParseSignTransactionResponse(
        JNIEnv *env,
        jobject thiz,
        jobject wallet,
        jstring psbt,
        jstring xfp,
        jstring response) {
    try {
        auto signedPsbt = Utils::TrezorParseSignTransactionResponse(
                Serializer::convert2CWallet(env, wallet),
                StringWrapper(env, psbt),
                StringWrapper(env, xfp),
                StringWrapper(env, response));
        return env->NewStringUTF(signedPsbt.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorSignMessage(
        JNIEnv *env,
        jobject thiz,
        jobject signer,
        jstring message) {
    try {
        auto deeplink = Utils::TrezorSignMessage(
                Serializer::convert2CSigner(env, signer),
                StringWrapper(env, message));
        return env->NewStringUTF(deeplink.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorGetSignMessagePath(
        JNIEnv *env,
        jobject thiz,
        jobject signer) {
    try {
        auto path = Utils::TrezorGetSignMessagePath(Serializer::convert2CSigner(env, signer));
        return env->NewStringUTF(path.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorParseSignMessageResponse(
        JNIEnv *env,
        jobject thiz,
        jstring response,
        jstring message) {
    try {
        auto signedMessage = Utils::TrezorParseSignMessage(StringWrapper(env, response));
        auto address = signedMessage.first;
        auto signature = signedMessage.second;
        auto rfc2440 = ExportBitcoinSignedMessage(
                BitcoinSignedMessage{StringWrapper(env, message), address, signature});
        return Deserializer::convert2JSignedMessage(env, address, signature, rfc2440);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSignedMessage(
        JNIEnv *env,
        jobject thiz,
        jobject signer,
        jstring message,
        jstring signature) {
    try {
        auto cSigner = Serializer::convert2CSigner(env, signer);
        std::string address = NunchukProvider::get()->nu->GetSignerAddress(cSigner);
        std::string signatureStr = StringWrapper(env, signature);
        auto rfc2440 = ExportBitcoinSignedMessage(
                BitcoinSignedMessage{StringWrapper(env, message), address, signatureStr});
        return Deserializer::convert2JSignedMessage(env, address, signatureStr, rfc2440);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorGetAddress(
        JNIEnv *env,
        jobject thiz,
        jobject wallet,
        jstring address,
        jstring path) {
    try {
        auto deeplink = Utils::TrezorGetAddress(
                Serializer::convert2CWallet(env, wallet),
                StringWrapper(env, address),
                StringWrapper(env, path));
        return env->NewStringUTF(deeplink.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_trezorParseGetAddressResponse(
        JNIEnv *env,
        jobject thiz,
        jstring response) {
    try {
        auto address = Utils::TrezorParseGetAddress(StringWrapper(env, response));
        return env->NewStringUTF(address.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_parseSignerString(JNIEnv *env, jobject thiz,
                                                                       jstring signer_string) {
    try {
        auto signer = Utils::ParseSignerString(StringWrapper(env, signer_string));
        return Deserializer::convert2JSigner(env, signer);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createNewDecoyPin(JNIEnv *env, jobject thiz,
                                                                       jstring storage_path,
                                                                       jstring pin) {
    try {
        auto exists = Utils::IsExistingDecoyPin(StringWrapper(env, storage_path),
                                                StringWrapper(env, pin));
        if (!exists) {
            Utils::NewDecoyPin(StringWrapper(env, storage_path), StringWrapper(env, pin));
        }
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_changeDecoyPin(JNIEnv *env, jobject thiz,
                                                                    jstring storage_path,
                                                                    jstring old_pin,
                                                                    jstring new_pin) {
    try {
        return Utils::ChangeDecoyPin(StringWrapper(env, storage_path),
                                     StringWrapper(env, old_pin),
                                     StringWrapper(env, new_pin));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}
extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_decoyPinExists(JNIEnv *env, jobject thiz,
                                                                    jstring storage_path,
                                                                    jstring pin) {
    try {
        return Utils::IsExistingDecoyPin(StringWrapper(env, storage_path),
                                         StringWrapper(env, pin));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_generateColdCardHealthCheckMessageString(
        JNIEnv *env,
        jobject thiz,
        jstring derivation_path,
        jstring message,
        jint address_type) {
    try {
        std::string msg = StringWrapper(env, message);
        AddressType addr_type = Serializer::convert2CAddressType(address_type);
        std::string result = Utils::GenerateColdCardHealthCheckMessage(
                StringWrapper(env, derivation_path),
                msg,
                addr_type
        );
        return env->NewStringUTF(result.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_extractColdcardMessageSignatureFromQr(
        JNIEnv *env,
        jobject thiz,
        jobject qr_data) {
    try {
        auto qr_list = Serializer::convert2CListString(env, qr_data);
        std::string signature = Utils::ExtractColdcardMessageSignature(qr_list);
        return env->NewStringUTF(signature.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_extractColdcardMessageSignature(
        JNIEnv *env,
        jobject thiz,
        jstring value) {
    try {
        std::string signature = Utils::ExtractColdcardMessageSignature(
                StringWrapper(env, value)
        );
        return env->NewStringUTF(signature.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_generatePassportMessageSigning(
        JNIEnv *env,
        jobject thiz,
        jstring derivation_path,
        jstring message,
        jint address_type) {
    try {
        std::string result = Utils::GeneratePassportMessageSigning(
                StringWrapper(env, derivation_path),
                StringWrapper(env, message),
                Serializer::convert2CAddressType(address_type)
        );
        return env->NewStringUTF(result.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_generateKruxMessageSigning(
        JNIEnv *env,
        jobject thiz,
        jstring derivation_path,
        jstring message,
        jint address_type) {
    try {
        std::string result = Utils::GenerateKruxMessageSigning(
                StringWrapper(env, derivation_path),
                StringWrapper(env, message),
                Serializer::convert2CAddressType(address_type)
        );
        return env->NewStringUTF(result.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_extractMessageSignature(
        JNIEnv *env,
        jobject thiz,
        jstring value) {
    try {
        std::string signature = Utils::ExtractMessageSignature(
                StringWrapper(env, value)
        );
        return env->NewStringUTF(signature.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_extractMessageSignatureFromQr(
        JNIEnv *env,
        jobject thiz,
        jobject qr_data) {
    try {
        auto qr_list = Serializer::convert2CListString(env, qr_data);
        std::string signature = Utils::ExtractMessageSignature(qr_list);
        return env->NewStringUTF(signature.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportBBQRJSON(
        JNIEnv *env,
        jobject thiz,
        jstring value,
        jint min_version,
        jint max_version) {
    try {
        auto result = Utils::ExportBBQRJSON(
                StringWrapper(env, value),
                min_version,
                max_version
        );
        return Deserializer::convert2JListString(env, result);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getUSDTAssetId(JNIEnv *env, jobject thiz) {
    try {
        AssetId asset = Utils::GetUSDTAssetId();
        return Deserializer::convert2JAssetIdHex(env, asset);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getLBTCAssetId(JNIEnv *env, jobject thiz) {
    try {
        AssetId asset = Utils::GetLBTCAssetId();
        return Deserializer::convert2JAssetIdHex(env, asset);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_handleJadePinQR(JNIEnv *env, jobject thiz,
                                                                    jobject qrs) {
    try {
        auto pin = Utils::HandleJadePinQR(Serializer::convert2CListString(env, qrs));
        return env->NewStringUTF(pin.c_str());
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] handleJadePinQR error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportJadePinQR(JNIEnv *env, jobject thiz,
                                                                    jstring pin,
                                                                    jint fragment_len) {
    try {
        auto parts = Utils::ExportJadePinQR(StringWrapper(env, pin), fragment_len);
        return Deserializer::convert2JListString(env, parts);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] exportJadePinQR error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_generateMessageSigningQR(
        JNIEnv *env,
        jobject thiz,
        jstring derivation_path,
        jstring message) {
    try {
        auto parts = Utils::GenerateMessageSigningQR(
                StringWrapper(env, derivation_path),
                StringWrapper(env, message)
        );
        return Deserializer::convert2JListString(env, parts);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportBitcoinSignedMessage(
        JNIEnv *env,
        jobject thiz,
        jstring message,
        jstring address,
        jstring signature) {
    try {
        auto rfc2440 = ExportBitcoinSignedMessage(BitcoinSignedMessage{
                StringWrapper(env, message),
                StringWrapper(env, address),
                StringWrapper(env, signature)
        });
        return env->NewStringUTF(rfc2440.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_migrateGuestToAccount(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring storage_path,
                                                                           jstring account,
                                                                           jstring passphrase,
                                                                           jboolean keep) {
    try {
        Utils::MigrateGuestToAccount(StringWrapper(env, storage_path),
                                     StringWrapper(env, account),
                                     StringWrapper(env, passphrase),
                                     keep == JNI_TRUE);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jintArray JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getGuestWalletSignerCount(JNIEnv *env,
                                                                               jobject thiz,
                                                                               jstring storage_path,
                                                                               jstring passphrase) {
    try {
        auto count = Utils::GetGuestWalletSignerCount(StringWrapper(env, storage_path),
                                                      StringWrapper(env, passphrase));
        jint values[2] = {count.first, count.second};
        jintArray result = env->NewIntArray(2);
        env->SetIntArrayRegion(result, 0, 2, values);
        return result;
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
