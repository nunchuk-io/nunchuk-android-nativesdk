#include <cstring>
#include <jni.h>
#include <syslog.h>
#include <nunchuk.h>
#include <iostream>
#include <sstream>
#include <string>
#include <initializer.h>
#include "deserializer.h"
#include "utils/ndef.hpp"

using namespace nunchuk;
using namespace nunchuk::ndef;

// Helper: call a setter method with a temporary jstring, then delete the local ref
static inline void callSetString(JNIEnv *env, jobject obj, jmethodID method, const char *value) {
    jstring jstr = env->NewStringUTF(value);
    env->CallVoidMethod(obj, method, jstr);
    env->DeleteLocalRef(jstr);
}

jobject Deserializer::convert2JBoolean(JNIEnv *env, const bool value) {
    jclass clazz = env->FindClass("java/lang/Boolean");
    jmethodID methodId = env->GetMethodID(clazz, "<init>", "(Z)V");
    return env->NewObject(clazz, methodId, value ? JNI_TRUE : JNI_FALSE);
}

jobject Deserializer::convert2JListString(JNIEnv *env, const std::vector<std::string> &values) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const std::string &s: values) {
        auto element = env->NewStringUTF(s.c_str());
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject
Deserializer::convert2JStringBooleanMap(JNIEnv *env,
                                        const std::map<std::string, bool> &signersMap) {
    syslog(LOG_DEBUG, "[JNI] convert2JStringBooleanMap");
    jclass clazz = env->FindClass("java/util/HashMap");
    jmethodID init = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, init);
    try {
        jmethodID putMethod = env->GetMethodID(clazz, "put",
                                               "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");
        if (!signersMap.empty()) {
            for (const auto &it: signersMap) {
                auto element = env->NewStringUTF(it.first.c_str());
                env->CallObjectMethod(instance, putMethod, element,
                                      convert2JBoolean(env, it.second));
                env->DeleteLocalRef(element);
            }
        }
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JStringBooleanMap error::%s", e.what());
    }
    return instance;
}

void Deserializer::convert2JException(JNIEnv *env, const BaseException &e) {
    static jclass clazz = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("com/nunchuk/android/exception/NCNativeException")));
    syslog(LOG_DEBUG, "[JNI] convert2JException()");
    std::string msg = std::to_string(e.code()) + ":" + e.what();
    env->ThrowNew(clazz, msg.c_str());
}

void Deserializer::convertStdException2JException(JNIEnv *env, const std::exception &e) {
    static jclass clazz = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("com/nunchuk/android/exception/NCNativeException")));
    syslog(LOG_DEBUG, "[JNI] convertStdException2JException()");
    env->ThrowNew(clazz, e.what());
}

jobject Deserializer::convert2JDevice(JNIEnv *env, const Device &device) {
    syslog(LOG_DEBUG, "[JNI] convert2JDevice()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/Device");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jmethodID setMasterFingerprintMethod = env->GetMethodID(clazz, "setMasterFingerprint", "(Ljava/lang/String;)V");
    jmethodID setTypeMethod = env->GetMethodID(clazz, "setType", "(Ljava/lang/String;)V");
    jmethodID setModelMethod = env->GetMethodID(clazz, "setModel", "(Ljava/lang/String;)V");
    jmethodID setPathMethod = env->GetMethodID(clazz, "setPath", "(Ljava/lang/String;)V");
    jmethodID setConnectedMethod = env->GetMethodID(clazz, "setConnected", "(Z)V");
    jmethodID setNeedPassPhraseSentMethod = env->GetMethodID(clazz, "setNeedPassPhraseSent", "(Z)V");
    jmethodID setNeedPinSetMethod = env->GetMethodID(clazz, "setNeedPinSet", "(Z)V");
    jmethodID setInitializedMethod = env->GetMethodID(clazz, "setInitialized", "(Z)V");
    jmethodID setTapsignerMethod = env->GetMethodID(clazz, "setTapsigner", "(Z)V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, setMasterFingerprintMethod, device.get_master_fingerprint().c_str());
        callSetString(env, instance, setTypeMethod, device.get_type().c_str());
        callSetString(env, instance, setModelMethod, device.get_model().c_str());
        callSetString(env, instance, setPathMethod, device.get_path().c_str());
        env->CallVoidMethod(instance, setConnectedMethod, device.connected());
        env->CallVoidMethod(instance, setNeedPassPhraseSentMethod, device.needs_pass_phrase_sent());
        env->CallVoidMethod(instance, setNeedPinSetMethod, device.needs_pin_sent());
        env->CallVoidMethod(instance, setInitializedMethod, device.initialized());
        env->CallVoidMethod(instance, setTapsignerMethod, device.is_tapsigner());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JDevice error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JDevices(JNIEnv *env, const std::vector<Device> &devices) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const Device &device: devices) {
        jobject element = convert2JDevice(env, device);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JAmount(JNIEnv *env, const Amount amount) {
    syslog(LOG_DEBUG, "[JNI] convert2JAmount()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/Amount");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jmethodID setValueMethod = env->GetMethodID(clazz, "setValue", "(J)V");
    jmethodID setFormattedValueMethod = env->GetMethodID(clazz, "setFormattedValue", "(Ljava/lang/String;)V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, setValueMethod, (int64_t) amount);
        callSetString(env, instance, setFormattedValueMethod, Utils::ValueFromAmount(amount).c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JAmount error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JTxInput(JNIEnv *env, const TxInput &input) {
    syslog(LOG_DEBUG, "[JNI] convert2JTxInput()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/TxInput");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jmethodID setFirstMethod = env->GetMethodID(clazz, "setFirst", "(Ljava/lang/String;)V");
    jmethodID setSecondMethod = env->GetMethodID(clazz, "setSecond", "(I)V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, setFirstMethod, input.txid.c_str());
        env->CallVoidMethod(instance, setSecondMethod, input.vout);
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JTxInput error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JTxInputs(JNIEnv *env, const std::vector<TxInput> &inputs) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const TxInput &input: inputs) {
        jobject element = convert2JTxInput(env, input);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JTxOutput(JNIEnv *env, const TxOutput &output) {
    syslog(LOG_DEBUG, "[JNI] convert2JTxOutput()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/TxOutput");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jmethodID setFirstMethod = env->GetMethodID(clazz, "setFirst", "(Ljava/lang/String;)V");
    jmethodID setSecondMethod = env->GetMethodID(clazz, "setSecond", "(Lcom/nunchuk/android/model/Amount;)V");
    jmethodID setIsChangeMethod = env->GetMethodID(clazz, "setChange", "(Z)V");
    jmethodID setIsReceiveMethod = env->GetMethodID(clazz, "setReceive", "(Z)V");
    jmethodID setUserAmountMethod = env->GetMethodID(clazz, "setUserAmount", "(Lcom/nunchuk/android/model/Amount;)V");
    jmethodID setAssetIdMethod = env->GetMethodID(clazz, "setAssetId", "(Ljava/lang/String;)V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, setFirstMethod, output.address.c_str());
        env->CallVoidMethod(instance, setSecondMethod, convert2JAmount(env, output.amount));
        env->CallVoidMethod(instance, setIsChangeMethod, output.isChange);
        env->CallVoidMethod(instance, setIsReceiveMethod, output.isReceive);
        env->CallVoidMethod(instance, setUserAmountMethod, convert2JAmount(env, output.userAmount));
        static const char hexmap[] = "0123456789abcdef";
        std::string assetHex;
        assetHex.reserve(output.assetId.size() * 2);
        for (unsigned char c: output.assetId) {
            assetHex.push_back(hexmap[c >> 4]);
            assetHex.push_back(hexmap[c & 0x0f]);
        }
        callSetString(env, instance, setAssetIdMethod, assetHex.c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JTxOutput error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JTxOutputs(JNIEnv *env, const std::vector<TxOutput> &outputs) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const TxOutput &output: outputs) {
        jobject element = convert2JTxOutput(env, output);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JAddressType(JNIEnv *env, const AddressType &type) {
    syslog(LOG_DEBUG, "[JNI] convert2JAddressType()");
    jstring className = env->NewStringUTF("com/nunchuk/android/type/AddressTypeHelper");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);

    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/AddressType;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) type);
}

jobject Deserializer::convert2JWalletType(JNIEnv *env, const WalletType &type) {
    syslog(LOG_DEBUG, "[JNI] convert2JWalletType()");
    jstring className = env->NewStringUTF("com/nunchuk/android/type/WalletTypeHelper");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);

    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/WalletType;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) type);
}

jobject Deserializer::convert2JSignerType(JNIEnv *env, const SignerType &type) {
    syslog(LOG_DEBUG, "[JNI] convert2JSignerType()");
    jstring className = env->NewStringUTF("com/nunchuk/android/type/SignerTypeHelper");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/SignerType;");
    return env->CallStaticObjectMethod(clazz, staticMethod, ((int) type) + 1);
}

jobject Deserializer::convert2JTransactionStatus(JNIEnv *env, const TransactionStatus &status) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/TransactionStatusHelper");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/TransactionStatus;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) status);
}

jobject Deserializer::convert2JCoinStatus(JNIEnv *env, const CoinStatus &status) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/CoinStatusHelper");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/CoinStatus;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) status);
}

jobject Deserializer::convert2JBSMSData(JNIEnv *env, const BSMSData &data) {
    syslog(LOG_DEBUG, "[JNI] convert2JBSMSData()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/BSMSData");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jmethodID setVersionMethod = env->GetMethodID(clazz, "setVersion", "(Ljava/lang/String;)V");
    jmethodID setDescriptorMethod = env->GetMethodID(clazz, "setDescriptor", "(Ljava/lang/String;)V");
    jmethodID setPathRestrictionsMethod = env->GetMethodID(clazz, "setPathRestrictions", "(Ljava/lang/String;)V");
    jmethodID setFirstAddressMethod = env->GetMethodID(clazz, "setFirstAddress", "(Ljava/lang/String;)V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, setVersionMethod, data.version.c_str());
        callSetString(env, instance, setDescriptorMethod, data.descriptor.c_str());
        callSetString(env, instance, setPathRestrictionsMethod, data.path_restrictions.c_str());
        callSetString(env, instance, setFirstAddressMethod, data.first_address.c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSigner error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JMasterSigner(JNIEnv *env, const MasterSigner &signer) {
    syslog(LOG_DEBUG, "[JNI] convert2JMasterSigner()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/MasterSigner");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jmethodID setIdMethod = env->GetMethodID(clazz, "setId", "(Ljava/lang/String;)V");
    jmethodID setNameMethod = env->GetMethodID(clazz, "setName", "(Ljava/lang/String;)V");
    jmethodID setDeviceMethod = env->GetMethodID(clazz, "setDevice", "(Lcom/nunchuk/android/model/Device;)V");
    jmethodID setLastHealthCheckMethod = env->GetMethodID(clazz, "setLastHealthCheck", "(J)V");
    jmethodID setSoftwareMethod = env->GetMethodID(clazz, "setSoftware", "(Z)V");
    jmethodID setTypeMethod = env->GetMethodID(clazz, "setType", "(Lcom/nunchuk/android/type/SignerType;)V");
    jmethodID setTagsMethod = env->GetMethodID(clazz, "setTags", "(Ljava/util/List;)V");
    jmethodID setVisibleMethod = env->GetMethodID(clazz, "setVisible", "(Z)V");
    jmethodID setNeedBackupMethod = env->GetMethodID(clazz, "setNeedBackup", "(Z)V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, setIdMethod, signer.get_id().c_str());
        callSetString(env, instance, setNameMethod, signer.get_name().c_str());
        env->CallVoidMethod(instance, setDeviceMethod, convert2JDevice(env, signer.get_device()));
        env->CallVoidMethod(instance, setLastHealthCheckMethod, static_cast<jlong>(signer.get_last_health_check()));
        env->CallVoidMethod(instance, setSoftwareMethod, signer.is_software());
        env->CallVoidMethod(instance, setTypeMethod, convert2JSignerType(env, signer.get_type()));
        env->CallVoidMethod(instance, setTagsMethod, convert2JSignerTags(env, signer.get_tags()));
        env->CallVoidMethod(instance, setVisibleMethod, signer.is_visible());
        env->CallVoidMethod(instance, setNeedBackupMethod, signer.need_backup());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSigner error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSigner(JNIEnv *env, const SingleSigner &signer) {
    syslog(LOG_DEBUG, "[JNI] convert2JSigner()");
    jstring className = env->NewStringUTF("com/nunchuk/android/model/SingleSigner");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, env->GetMethodID(clazz, "setName", "(Ljava/lang/String;)V"),
                      signer.get_name().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setXpub", "(Ljava/lang/String;)V"),
                      signer.get_xpub().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setDerivationPath", "(Ljava/lang/String;)V"),
                      signer.get_derivation_path().c_str());
        
        // Set external_internal_index
        auto external_internal_index = signer.get_external_internal_index();
        // Create Kotlin Pair object
        jstring pairClassName = env->NewStringUTF("kotlin/Pair");
        jclass pairClass = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                                     Initializer::get()->loadClassMethod,
                                                                     pairClassName));
        env->DeleteLocalRef(pairClassName);
        jmethodID pairConstructor = env->GetMethodID(pairClass, "<init>", "(Ljava/lang/Object;Ljava/lang/Object;)V");
        
        jclass integerClass = env->FindClass("java/lang/Integer");
        jmethodID integerConstructor = env->GetMethodID(integerClass, "<init>", "(I)V");
        jobject firstInt = env->NewObject(integerClass, integerConstructor, external_internal_index.first);
        jobject secondInt = env->NewObject(integerClass, integerConstructor, external_internal_index.second);
        
        // Create the Pair object
        jobject pairObject = env->NewObject(pairClass, pairConstructor, firstInt, secondInt);
        
        // Set the external_internal_index
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setExternalInternalIndex", "(Lkotlin/Pair;)V"),
                            pairObject);
        
        // Clean up local references
        env->DeleteLocalRef(pairClass);
        env->DeleteLocalRef(firstInt);
        env->DeleteLocalRef(secondInt);
        env->DeleteLocalRef(pairObject);
        
        callSetString(env, instance, env->GetMethodID(clazz, "setMasterFingerprint", "(Ljava/lang/String;)V"),
                      signer.get_master_fingerprint().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setPublicKey", "(Ljava/lang/String;)V"),
                      signer.get_public_key().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setMasterSignerId", "(Ljava/lang/String;)V"),
                      signer.get_master_signer_id().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setLastHealthCheck", "(J)V"),
                            static_cast<jlong>(signer.get_last_health_check()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setUsed", "(Z)V"), signer.is_used());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setHasMasterSigner", "(Z)V"),
                            signer.has_master_signer());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setType",
                                                       "(Lcom/nunchuk/android/type/SignerType;)V"),
                            convert2JSignerType(env, signer.get_type()));
        callSetString(env, instance, env->GetMethodID(clazz, "setDescriptor", "(Ljava/lang/String;)V"),
                      signer.get_descriptor().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTags", "(Ljava/util/List;)V"),
                            convert2JSignerTags(env, signer.get_tags()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setVisible", "(Z)V"),
                            signer.is_visible());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setIndex", "(I)V"),
                            Utils::GetIndexFromPath(signer.get_derivation_path()));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSigner error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSigners(JNIEnv *env, const std::vector<SingleSigner> &signers) {
    syslog(LOG_DEBUG, "[JNI] convert2JSigners()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const SingleSigner &s: signers) {
        jobject element = convert2JSigner(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject
Deserializer::convert2JMasterSigners(JNIEnv *env, const std::vector<MasterSigner> &signers) {
    syslog(LOG_DEBUG, "[JNI] convert2JMasterSigners()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const MasterSigner &s: signers) {
        jobject element = convert2JMasterSigner(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JWallet(JNIEnv *env, const Wallet &wallet) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/Wallet");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        jobject signers = convert2JSigners(env, wallet.get_signers());
        callSetString(env, instance, env->GetMethodID(clazz, "setId", "(Ljava/lang/String;)V"),
                      wallet.get_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setName", "(Ljava/lang/String;)V"),
                      wallet.get_name().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTotalRequireSigns", "(I)V"),
                            wallet.get_m());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSigners", "(Ljava/util/List;)V"),
                            signers);
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setEscrow", "(Z)V"),
                            wallet.is_escrow());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setBalance",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, wallet.get_unconfirmed_balance()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setUsdtBalance",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, wallet.get_asset_balance(Utils::GetUSDTAssetId())));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setLbtcBalance",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, wallet.get_asset_balance(Utils::GetLBTCAssetId())));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAddressType",
                                                       "(Lcom/nunchuk/android/type/AddressType;)V"),
                            convert2JAddressType(env, wallet.get_address_type()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setCreateDate", "(J)V"),
                            static_cast<jlong>(wallet.get_create_date()));
        callSetString(env, instance, env->GetMethodID(clazz, "setDescription", "(Ljava/lang/String;)V"),
                      wallet.get_description().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setGapLimit", "(I)V"),
                            wallet.get_gap_limit());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setNeedBackup", "(Z)V"),
                            wallet.need_backup());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setWalletTemplate",
                                                       "(Lcom/nunchuk/android/type/WalletTemplate;)V"),
                            convert2JWalletTemplate(env, wallet.get_wallet_template()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setArchived", "(Z)V"), wallet.is_archived());
        callSetString(env, instance, env->GetMethodID(clazz, "setMiniscript", "(Ljava/lang/String;)V"),
                      wallet.get_miniscript().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setWalletType",
                                                       "(Lcom/nunchuk/android/type/WalletType;)V"),
                            convert2JWalletType(env, wallet.get_wallet_type()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setNeedsPassphrase", "(Z)V"),
                            wallet.needs_passphrase());
        syslog(LOG_DEBUG, "[JNI] convert2JWallet balance::%s",
               Utils::ValueFromAmount(wallet.get_balance()).c_str());
    } catch (std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JWallet error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JWallets(JNIEnv *env, const std::vector<Wallet> &wallets) {
    syslog(LOG_DEBUG, "[JNI] convert2JWallets()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    if (wallets.empty()) {
        syslog(LOG_DEBUG, "[JNI] wallets empty");
        return arrayListInstance;
    } else {
        syslog(LOG_DEBUG, "[JNI] wallets size:: %lu", wallets.size());
        for (const Wallet &s: wallets) {
            jobject element = convert2JWallet(env, s);
            env->CallBooleanMethod(arrayListInstance, addMethod, element);
            env->DeleteLocalRef(element);
        }
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JTransaction(JNIEnv *env, const Transaction &transaction,
                                           const Amount amount) {
    syslog(LOG_DEBUG, "[JNI] convert2JTransaction()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/Transaction");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        Amount total = (transaction.is_receive() ? transaction.get_sub_amount() : (
                transaction.get_sub_amount() + transaction.get_fee()));
        callSetString(env, instance, env->GetMethodID(clazz, "setTxId", "(Ljava/lang/String;)V"),
                      transaction.get_txid().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setHeight", "(I)V"),
                            transaction.get_height());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setInputs", "(Ljava/util/List;)V"),
                            convert2JTxInputs(env, transaction.get_inputs()));
        const auto &allOutputs = transaction.get_outputs();
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setOutputs", "(Ljava/util/List;)V"),
                            convert2JTxOutputs(env, allOutputs));
        std::vector<TxOutput> receiveOutputs;
        std::vector<TxOutput> userOutputs;
        int changeIndex = -1;
        for (size_t i = 0; i < allOutputs.size(); ++i) {
            const auto &o = allOutputs[i];
            if (o.isReceive) receiveOutputs.push_back(o);
            if (o.userAmount != 0) userOutputs.push_back(o);
            if (o.isChange && changeIndex < 0) changeIndex = static_cast<int>(i);
        }
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setReceiveOutputs", "(Ljava/util/List;)V"),
                            convert2JTxOutputs(env, receiveOutputs));
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setUserOutputs", "(Ljava/util/List;)V"),
                            convert2JTxOutputs(env, userOutputs));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setChangeIndex", "(I)V"),
                            changeIndex);
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setM", "(I)V"), transaction.get_m());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSigners", "(Ljava/util/Map;)V"),
                            convert2JStringBooleanMap(env, transaction.get_signers()));
        callSetString(env, instance, env->GetMethodID(clazz, "setMemo", "(Ljava/lang/String;)V"),
                      transaction.get_memo().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setStatus",
                                                       "(Lcom/nunchuk/android/type/TransactionStatus;)V"),
                            convert2JTransactionStatus(env, transaction.get_status()));
        callSetString(env, instance, env->GetMethodID(clazz, "setReplacedByTxid", "(Ljava/lang/String;)V"),
                      transaction.get_replaced_by_txid().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setReplacedTxid", "(Ljava/lang/String;)V"),
                      transaction.get_replace_txid().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setFee",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, transaction.get_fee()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setFeeRate",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, transaction.get_fee_rate()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setBlockTime", "(J)V"),
                            static_cast<jlong>(transaction.get_blocktime()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSubtractFeeFromAmount", "(Z)V"),
                            transaction.subtract_fee_from_amount());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setReceive", "(Z)V"),
                            transaction.is_receive());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSubAmount",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, transaction.get_sub_amount()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTotalAmount",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, total));
        callSetString(env, instance, env->GetMethodID(clazz, "setPsbt", "(Ljava/lang/String;)V"),
                      transaction.get_psbt().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setCpfpFee",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, amount));
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setKeySetStatus", "(Ljava/util/List;)V"),
                            convert2JKeySetStatus(env, transaction.get_keyset_status()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setLockTime", "(J)V"),
                            static_cast<jlong>(transaction.get_lock_time()));
        callSetString(env, instance, env->GetMethodID(clazz, "setRaw", "(Ljava/lang/String;)V"),
                      transaction.get_raw().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSignedSigner", "(Ljava/util/List;)V"),
                            convert2JSigners(env, transaction.get_signed()));
    } catch (std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JTransaction error::%s", e.what());
    }
    return instance;
}

jobject
Deserializer::convert2JKeySetStatus(JNIEnv *env, const std::vector<KeysetStatus> &keySetStatus) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAddMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, arrayListConstructor);

    jclass keySetStatusClass = env->FindClass("com/nunchuk/android/model/KeySetStatus");
    jmethodID keySetStatusConstructor = env->GetMethodID(keySetStatusClass, "<init>", "()V");
    jmethodID setStatusMethod = env->GetMethodID(keySetStatusClass, "setStatus", "(Lcom/nunchuk/android/type/TransactionStatus;)V");
    jmethodID setSignerStatusMethod = env->GetMethodID(keySetStatusClass, "setSignerStatus", "(Ljava/util/Map;)V");
    
    for (const auto &status: keySetStatus) {
        jobject keySetStatusInstance = env->NewObject(keySetStatusClass, keySetStatusConstructor);

        env->CallVoidMethod(keySetStatusInstance, setStatusMethod,
                            convert2JTransactionStatus(env, status.first));
        env->CallVoidMethod(keySetStatusInstance, setSignerStatusMethod,
                            convert2JStringBooleanMap(env, status.second));

        env->CallBooleanMethod(arrayListInstance, arrayListAddMethod, keySetStatusInstance);
        env->DeleteLocalRef(keySetStatusInstance);
    }

    return arrayListInstance;
}

jobject Deserializer::convert2JTransaction(JNIEnv *env, const Transaction &transaction) {
    return convert2JTransaction(env, transaction, 0);
}

jobject
Deserializer::convert2JTransactions(JNIEnv *env, const std::vector<Transaction> &transactions) {
    syslog(LOG_DEBUG, "[JNI] convert2JMasterSigners()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const Transaction &s: transactions) {
        jobject element = convert2JTransaction(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JMatrixEvent(JNIEnv *env, const NunchukMatrixEvent &event) {
    syslog(LOG_DEBUG, "[JNI] convert2JMatrixEvent()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/NunchukMatrixEvent");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        syslog(LOG_DEBUG, "[JNI]content::%s", event.get_content().c_str());
        syslog(LOG_DEBUG, "[JNI]roomId::%s", event.get_room_id().c_str());
        syslog(LOG_DEBUG, "[JNI]sender::%s", event.get_sender().c_str());
        syslog(LOG_DEBUG, "[JNI]time::%ld", event.get_ts());
        callSetString(env, instance, env->GetMethodID(clazz, "setType", "(Ljava/lang/String;)V"),
                      event.get_type().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setContent", "(Ljava/lang/String;)V"),
                      event.get_content().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setEventId", "(Ljava/lang/String;)V"),
                      event.get_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setRoomId", "(Ljava/lang/String;)V"),
                      event.get_room_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setSender", "(Ljava/lang/String;)V"),
                      event.get_sender().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTime", "(J)V"), static_cast<jlong>(event.get_ts()));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JMatrixEvent error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JRoomWallet(JNIEnv *env, const RoomWallet &wallet) {
    syslog(LOG_DEBUG, "[JNI] convert2JRoomWallet()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/RoomWallet");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        syslog(LOG_DEBUG, "[JNI]walletId::%s", wallet.get_wallet_id().c_str());
        syslog(LOG_DEBUG, "[JNI]roomId::%s", wallet.get_room_id().c_str());
        syslog(LOG_DEBUG, "[JNI]jsonContent::%s", wallet.get_json_content().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setRoomId", "(Ljava/lang/String;)V"),
                      wallet.get_room_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setWalletId", "(Ljava/lang/String;)V"),
                      wallet.get_wallet_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setInitEventId", "(Ljava/lang/String;)V"),
                      wallet.get_init_event_id().c_str());
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setJoinEventIds", "(Ljava/util/List;)V"),
                            convert2JListString(env, wallet.get_join_event_ids()));
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setLeaveEventIds", "(Ljava/util/List;)V"),
                            convert2JListString(env, wallet.get_leave_event_ids()));
        callSetString(env, instance, env->GetMethodID(clazz, "setFinalizeEventId", "(Ljava/lang/String;)V"),
                      wallet.get_finalize_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setCancelEventId", "(Ljava/lang/String;)V"),
                      wallet.get_cancel_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setReadyEventId", "(Ljava/lang/String;)V"),
                      wallet.get_ready_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setDeleteEventId", "(Ljava/lang/String;)V"),
                      wallet.get_delete_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setJsonContent", "(Ljava/lang/String;)V"),
                      wallet.get_json_content().c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JRoomWallet error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JRoomWallets(JNIEnv *env, const std::vector<RoomWallet> &wallets) {
    syslog(LOG_DEBUG, "[JNI] convert2JRoomWallets()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const RoomWallet &s: wallets) {
        jobject element = convert2JRoomWallet(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JRoomTransaction(JNIEnv *env, const RoomTransaction &transaction) {
    syslog(LOG_DEBUG, "[JNI] convert2JRoomTransaction()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/RoomTransaction");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        syslog(LOG_DEBUG, "[JNI]walletId::%s", transaction.get_wallet_id().c_str());
        syslog(LOG_DEBUG, "[JNI]roomId::%s", transaction.get_room_id().c_str());
        syslog(LOG_DEBUG, "[JNI]txId::%s", transaction.get_tx_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setRoomId", "(Ljava/lang/String;)V"),
                      transaction.get_room_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setWalletId", "(Ljava/lang/String;)V"),
                      transaction.get_wallet_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setTxId", "(Ljava/lang/String;)V"),
                      transaction.get_tx_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setInitEventId", "(Ljava/lang/String;)V"),
                      transaction.get_init_event_id().c_str());
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setSignEventIds", "(Ljava/util/List;)V"),
                            convert2JListString(env, transaction.get_sign_event_ids()));
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setRejectEventIds", "(Ljava/util/List;)V"),
                            convert2JListString(env, transaction.get_reject_event_ids()));
        callSetString(env, instance, env->GetMethodID(clazz, "setBroadcastEventId", "(Ljava/lang/String;)V"),
                      transaction.get_broadcast_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setCancelEventId", "(Ljava/lang/String;)V"),
                      transaction.get_cancel_event_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setReadyEventId", "(Ljava/lang/String;)V"),
                      transaction.get_ready_event_id().c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JRoomTransaction error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JRoomTransactions(JNIEnv *env,
                                                const std::vector<RoomTransaction> &transactions) {
    syslog(LOG_DEBUG, "[JNI] convert2JRoomTransactions()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const RoomTransaction &s: transactions) {
        jobject element = convert2JRoomTransaction(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JConnectionStatus(JNIEnv *env, const ConnectionStatus &status) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/ConnectionStatusTypeHelper");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/ConnectionStatus;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) status);
}

jobject Deserializer::convert2JHealthStatus(JNIEnv *env, const HealthStatus &status) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/HealthStatusTypeHelper");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/HealthStatus;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) status);
}

jobject Deserializer::convert2JTapSignerStatus(JNIEnv *env, const TapsignerStatus &status) {
    syslog(LOG_DEBUG, "[JNI] convert2JTapSignerStatus()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/TapSignerStatus");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setNeedSetup", "(Z)V"),
                            status.need_setup());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setCreateSigner", "(Z)V"),
                            status.is_master_signer());
        auto back_up_data = status.get_backup_data();
        jbyteArray ret = env->NewByteArray(back_up_data.size());
        env->SetByteArrayRegion(ret, 0, back_up_data.size(), (jbyte *) back_up_data.data());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setBackupKey", "([B)V"), ret);
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAuthDelayInSecond", "(I)V"),
                            status.get_auth_delay());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setBirthHeight", "(I)V"),
                            status.get_birth_height());
        callSetString(env, instance, env->GetMethodID(clazz, "setIdent", "(Ljava/lang/String;)V"),
                      status.get_card_ident().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setMasterSignerId", "(Ljava/lang/String;)V"),
                      status.get_master_signer_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setVersion", "(Ljava/lang/String;)V"),
                      status.get_version().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTestNet", "(Z)V"),
                            status.is_testnet());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JTapSignerStatus error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSatsCardSlotStatus(JNIEnv *env, const SatscardSlot::Status &status) {
    syslog(LOG_DEBUG, "[JNI] convert2JSatsCardSlotStatus()");
    jclass clazz = env->FindClass("com/nunchuk/android/type/SatsCardSlotStatusHelper");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/SatsCardSlotStatus;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) status);
}

jobject Deserializer::convert2JSatsCardSlot(JNIEnv *env, const SatscardSlot &slot) {
    syslog(LOG_DEBUG, "[JNI] convert2JSatsCardSlot()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/SatsCardSlot");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setIndex", "(I)V"),
                            slot.get_index());
        callSetString(env, instance, env->GetMethodID(clazz, "setAddress", "(Ljava/lang/String;)V"),
                      slot.get_address().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setStatus",
                                                       "(Lcom/nunchuk/android/type/SatsCardSlotStatus;)V"),
                            convert2JSatsCardSlotStatus(env, slot.get_status()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setConfirmed", "(Z)V"),
                            slot.is_confirmed());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setBalance",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, slot.get_balance()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setOutputs", "(Ljava/util/List;)V"),
                            convert2JUnspentOutputs(env, slot.get_utxos()));
        auto priv_key = slot.get_privkey();
        jbyteArray private_key_byte_array = env->NewByteArray(priv_key.size());
        env->SetByteArrayRegion(private_key_byte_array, 0, priv_key.size(),
                                (jbyte *) priv_key.data());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setPrivateKey", "([B)V"),
                            private_key_byte_array);

        auto public_key = slot.get_pubkey();
        jbyteArray public_key_byte_array = env->NewByteArray(public_key.size());
        env->SetByteArrayRegion(public_key_byte_array, 0, public_key.size(),
                                (jbyte *) public_key.data());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setPublicKey", "([B)V"),
                            public_key_byte_array);

        auto chain_code = slot.get_chain_code();
        jbyteArray chain_code_array = env->NewByteArray(chain_code.size());
        env->SetByteArrayRegion(chain_code_array, 0, chain_code.size(),
                                (jbyte *) chain_code.data());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setChainCode", "([B)V"),
                            chain_code_array);

        auto master_private_key = slot.get_master_privkey();
        jbyteArray master_private_key_array = env->NewByteArray(master_private_key.size());
        env->SetByteArrayRegion(master_private_key_array, 0, master_private_key.size(),
                                (jbyte *) master_private_key.data());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setMasterPrivateKey", "([B)V"),
                            master_private_key_array);
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSatsCardSlotStatus error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSatsCardStatus(JNIEnv *env, const SatscardStatus &status) {
    syslog(LOG_DEBUG, "[JNI] convert2JSatsCardStatus()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/SatsCardStatus");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setNeedSetup", "(Z)V"),
                            status.need_setup());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setActiveSlotIndex", "(I)V"),
                            status.get_active_slot_index());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setNumberOfSlot", "(I)V"),
                            status.get_number_of_slots());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setUsedUp", "(Z)V"),
                            status.is_used_up());
        callSetString(env, instance, env->GetMethodID(clazz, "setIdent", "(Ljava/lang/String;)V"),
                      status.get_card_ident().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAuthDelayInSecond", "(I)V"),
                            status.get_auth_delay());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSlots", "(Ljava/util/List;)V"),
                            convert2JSatsCardSlots(env, status.get_slots()));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSatsCardStatus error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSatsCardSlots(JNIEnv *env, const std::vector<SatscardSlot> &slots) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const SatscardSlot &slot: slots) {
        jobject element = convert2JSatsCardSlot(env, slot);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JUnspentOutput(JNIEnv *env, const UnspentOutput &output) {
    syslog(LOG_DEBUG, "[JNI] convert2JUnspentOutput()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/UnspentOutput");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, env->GetMethodID(clazz, "setTxid", "(Ljava/lang/String;)V"),
                      output.get_txid().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setAddress", "(Ljava/lang/String;)V"),
                      output.get_address().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setVout", "(I)V"),
                            output.get_vout());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setHeight", "(I)V"),
                            output.get_height());
        callSetString(env, instance, env->GetMethodID(clazz, "setMemo", "(Ljava/lang/String;)V"),
                      output.get_memo().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setChange", "(Z)V"),
                            output.is_change());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setLocked", "(Z)V"),
                            output.is_locked());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTime", "(J)V"),
                            static_cast<jlong>(output.get_blocktime()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setScheduleTime", "(J)V"),
                            static_cast<jlong>(output.get_schedule_time()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setStatus",
                                                       "(Lcom/nunchuk/android/type/CoinStatus;)V"),
                            convert2JCoinStatus(env, output.get_status()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTags", "(Ljava/util/Set;)V"),
                            convert2JInts(env, output.get_tags()));
        env->CallVoidMethod(instance,

                            env->GetMethodID(clazz, "setCollection", "(Ljava/util/Set;)V"),
                            convert2JInts(env, output.get_collections()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAmount",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, output.get_amount()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setLockBased",
                                                       "(Lcom/nunchuk/android/type/MiniscriptTimelockBased;)V"),
                            convert2JMiniscriptTimelockBased(env, output.get_lock_based()));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTimelocks", "(Ljava/util/List;)V"),
                            convert2JLongs(env, output.get_timelocks()));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JUnspentOutput error::%s", e.what());
    }
    return instance;
}

jobject
Deserializer::convert2JUnspentOutputs(JNIEnv *env, const std::vector<UnspentOutput> &outputs) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const UnspentOutput &output: outputs) {
        jobject element = convert2JUnspentOutput(env, output);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jbyteArray Deserializer::convert2JByteArray(JNIEnv *env, const std::vector<unsigned char> &bytes) {
    jbyteArray ret = env->NewByteArray(bytes.size());
    env->SetByteArrayRegion(ret, 0, bytes.size(), reinterpret_cast<const jbyte *>(bytes.data()));
    return ret;
}

jobject Deserializer::convert2JRecord(JNIEnv *env, const NDEFRecord &record) {
    static auto NdefRecordClass = (jclass) env->NewGlobalRef(
            env->FindClass("android/nfc/NdefRecord"));
    jmethodID constructor = env->GetMethodID(NdefRecordClass, "<init>", "(S[B[B[B)V");
    jobject ret = env->NewObject(NdefRecordClass, constructor,
                                 record.typeNameFormat,
                                 convert2JByteArray(env, record.type),
                                 convert2JByteArray(env, record.id),
                                 convert2JByteArray(env, record.payload)
    );
    return ret;
}

jobjectArray Deserializer::convert2JRecords(JNIEnv *env, const std::vector<NDEFRecord> &records) {
    static auto NdefRecordClass = (jclass) env->NewGlobalRef(
            env->FindClass("android/nfc/NdefRecord"));
    jobjectArray ret = env->NewObjectArray(records.size(), NdefRecordClass, nullptr);
    for (int i = 0; i < records.size(); ++i) {
        env->SetObjectArrayElement(ret, i, convert2JRecord(env, records[i]));
    }
    return ret;
}

jobject Deserializer::convert2JPrimaryKeys(JNIEnv *env, const std::vector<PrimaryKey> &keys) {
    syslog(LOG_DEBUG, "[JNI] convert2JPrimaryKeys()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const PrimaryKey &s: keys) {
        jobject element = convert2JPrimaryKey(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JPrimaryKey(JNIEnv *env, const PrimaryKey &key) {
    syslog(LOG_DEBUG, "[JNI] convert2JPrimaryKey()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/PrimaryKey");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, env->GetMethodID(clazz, "setName", "(Ljava/lang/String;)V"),
                      key.get_name().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setMasterFingerprint", "(Ljava/lang/String;)V"),
                      key.get_master_fingerprint().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setAccount", "(Ljava/lang/String;)V"),
                      key.get_account().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setAddress", "(Ljava/lang/String;)V"),
                      key.get_address().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setDecoyPin", "(Ljava/lang/String;)V"),
                      key.get_decoy_pin().c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSigner error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JBtcUri(JNIEnv *env, const BtcUri &btcUri) {
    syslog(LOG_DEBUG, "[JNI] convert2JBtcUri()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/BtcUri");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAmount",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, btcUri.amount));
        callSetString(env, instance, env->GetMethodID(clazz, "setAddress", "(Ljava/lang/String;)V"),
                      btcUri.address.c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setLabel", "(Ljava/lang/String;)V"),
                      btcUri.label.c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setMessage", "(Ljava/lang/String;)V"),
                      btcUri.message.c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JBtcUri error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSignedMessage(JNIEnv *env, const std::string &address,
                                             const std::string &signature,
                                             const std::string &rfc2440) {
    syslog(LOG_DEBUG, "[JNI] convert2JSignedMessage()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/SignedMessage");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, env->GetMethodID(clazz, "setAddress", "(Ljava/lang/String;)V"),
                      address.c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setSignature", "(Ljava/lang/String;)V"),
                      signature.c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setRfc2440", "(Ljava/lang/String;)V"),
                      rfc2440.c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JSignedMessage error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JColdCardHealth(JNIEnv *env, const HealthStatus &status,
                                              const std::string signature) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/ColdCardHealth");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, env->GetMethodID(clazz, "setSignature", "(Ljava/lang/String;)V"),
                      signature.c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setStatus",
                                                       "(Lcom/nunchuk/android/type/HealthStatus;)V"),
                            convert2JHealthStatus(env, status));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JColdCardHealth error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JSignerTag(JNIEnv *env, const SignerTag &tag) {
    jstring className = env->NewStringUTF("com/nunchuk/android/type/SignerTagHelper");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/SignerTag;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) tag);
}

jobject Deserializer::convert2JSignerTags(JNIEnv *env, const std::vector<SignerTag> &tags) {
    syslog(LOG_DEBUG, "[JNI] convert2JSignerTags()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const SignerTag &s: tags) {
        jobject element = convert2JSignerTag(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JInt(JNIEnv *env, const int value) {
    jclass clazz = env->FindClass("java/lang/Integer");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "valueOf", "(I)Ljava/lang/Integer;");
    return env->CallStaticObjectMethod(clazz, staticMethod, value);
}

jobject Deserializer::convert2JInts(JNIEnv *env, const std::vector<int> &value) {
    syslog(LOG_DEBUG, "[JNI] convert2JSignerTags()");
    static auto setClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/HashSet")));
    static jmethodID constructor = env->GetMethodID(setClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(setClass, "add", "(Ljava/lang/Object;)Z");
    jobject setInstance = env->NewObject(setClass, constructor);
    for (auto i: value) {
        jobject intObj = convert2JInt(env, i);
        env->CallBooleanMethod(setInstance, addMethod, intObj);
        env->DeleteLocalRef(intObj);
    }
    return setInstance;
}

jobject Deserializer::convert2JLong(JNIEnv *env, const int64_t value) {
    jclass clazz = env->FindClass("java/lang/Long");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "valueOf", "(J)Ljava/lang/Long;");
    return env->CallStaticObjectMethod(clazz, staticMethod, value);
}

jobject Deserializer::convert2JLongs(JNIEnv *env, const std::vector<int64_t> &value) {
    syslog(LOG_DEBUG, "[JNI] convert2JLongs()");
    static auto listClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(listClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(listClass, "add", "(Ljava/lang/Object;)Z");
    jobject listInstance = env->NewObject(listClass, constructor);
    for (auto i: value) {
        jobject longObj = convert2JLong(env, i);
        env->CallBooleanMethod(listInstance, addMethod, longObj);
        env->DeleteLocalRef(longObj);
    }
    return listInstance;
}

jobject Deserializer::convert2JCoinTag(JNIEnv *env, const CoinTag &tag) {
    syslog(LOG_DEBUG, "[JNI] convert2JCoinTag()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/CoinTag");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setId", "(I)V"), tag.get_id());
        callSetString(env, instance, env->GetMethodID(clazz, "setName", "(Ljava/lang/String;)V"),
                      tag.get_name().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setColor", "(Ljava/lang/String;)V"),
                      tag.get_color().c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JCoinTag error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JCoinTags(JNIEnv *env, const std::vector<CoinTag> &tags) {
    syslog(LOG_DEBUG, "[JNI] convert2JCoinTags()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const CoinTag &s: tags) {
        jobject element = convert2JCoinTag(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JCoinCollection(JNIEnv *env, const CoinCollection &collection) {
    syslog(LOG_DEBUG, "[JNI] convert2JCoinCollection()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/CoinCollection");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setId", "(I)V"),
                            collection.get_id());
        callSetString(env, instance, env->GetMethodID(clazz, "setName", "(Ljava/lang/String;)V"),
                      collection.get_name().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAddNewCoin", "(Z)V"),
                            collection.is_add_new_coin());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setAutoLock", "(Z)V"),
                            collection.is_auto_lock());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTagIds", "(Ljava/util/Set;)V"),
                            convert2JInts(env, collection.get_add_coins_with_tag()));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JCoinCollection error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JCoinCollections(JNIEnv *env,
                                               const std::vector<CoinCollection> &collections) {
    syslog(LOG_DEBUG, "[JNI] convert2JCoinCollections()");
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const CoinCollection &s: collections) {
        jobject element = convert2JCoinCollection(env, s);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject
Deserializer::convert2JCollectionUnspentOutputs(JNIEnv *env,
                                                const std::vector<std::vector<UnspentOutput>> &outputs) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const std::vector<UnspentOutput> &output: outputs) {
        jobject element = convert2JUnspentOutputs(env, output);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JPairAmount(JNIEnv *env, const std::pair<Amount, Amount> &pair) {
    syslog(LOG_DEBUG, "[JNI] convert2JPairAmount()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/PairAmount");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setFirst",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, pair.first));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setSecond",
                                                       "(Lcom/nunchuk/android/model/Amount;)V"),
                            convert2JAmount(env, pair.second));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JPairAmount error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JDraftRollOverTransaction(JNIEnv *env, const Transaction &transaction,
                                                        const std::vector<int> &tagIds,
                                                        const std::vector<int> &collectionIds) {
    syslog(LOG_DEBUG, "[JNI] convert2JDraftRollOverTransaction()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/DraftRollOverTransaction");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        jobject element = convert2JTransaction(env, transaction);
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTransaction",
                                                       "(Lcom/nunchuk/android/model/Transaction;)V"),
                            element);
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTagIds", "(Ljava/util/Set;)V"),
                            convert2JInts(env, tagIds));
        env->CallVoidMethod(instance,
                            env->GetMethodID(clazz, "setCollectionIds", "(Ljava/util/Set;)V"),
                            convert2JInts(env, collectionIds));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JDraftRollOverTransaction error::%s", e.what());
    }
    return instance;
}

jobjectArray Deserializer::convert2JDraftRollOverTransactions(JNIEnv *env,
                                                              const std::map<std::pair<std::set<int>, std::set<int>>, Transaction> txs) {
    syslog(LOG_DEBUG, "[JNI] convert2JDraftRollOverTransactions()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/DraftRollOverTransaction");
    jobjectArray ret = env->NewObjectArray(txs.size(), clazz, nullptr);
    int i = 0;
    for (const auto &tx: txs) {
        jobject element = convert2JDraftRollOverTransaction(env, tx.second,
                                                            std::vector<int>(tx.first.first.begin(),
                                                                             tx.first.first.end()),
                                                            std::vector<int>(
                                                                    tx.first.second.begin(),
                                                                    tx.first.second.end()));
        env->SetObjectArrayElement(ret, i++, element);
        env->DeleteLocalRef(element);
    }
    return ret;
}

jobject Deserializer::convert2JGroupSandbox(JNIEnv *env, const GroupSandbox &sandbox) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupSandbox()");
    jstring className = env->NewStringUTF("com/nunchuk/android/model/GroupSandbox");
    jclass clazz = reinterpret_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                                  Initializer::get()->loadClassMethod,
                                                                  className));
    env->DeleteLocalRef(className);
    syslog(LOG_DEBUG, "[JNI] name::%s", sandbox.get_name().c_str());
    syslog(LOG_DEBUG, "[JNI] id::%s", sandbox.get_id().c_str());

    jmethodID constructor = env->GetMethodID(clazz, "<init>",
                                             "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;IILcom/nunchuk/android/type/AddressType;Ljava/util/List;ZLjava/lang/String;Ljava/util/List;Lcom/nunchuk/android/type/WalletType;Ljava/lang/String;Ljava/util/Map;Ljava/util/Map;Lcom/nunchuk/android/model/GroupPlatformKey;ILjava/util/List;)V");

    className = env->NewStringUTF("com/nunchuk/android/model/OccupiedSlot");
    jclass occupiedSlotClass = reinterpret_cast<jclass>(env->CallObjectMethod(
            Initializer::get()->classLoader,
            Initializer::get()->loadClassMethod,
            className));
    env->DeleteLocalRef(className);

    jmethodID occupiedSlotConstructor = env->GetMethodID(occupiedSlotClass, "<init>",
                                                         "(JLjava/lang/String;)V");

    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject occupiedSlots = env->NewObject(arrayListClass, arrayListConstructor);
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(ILjava/lang/Object;)V");

    for (int i = 0; i < sandbox.get_signers().size(); i++) {
        env->CallVoidMethod(occupiedSlots, addMethod, i, nullptr);
    }

    for (int index = 0; index < sandbox.get_signers().size(); index++) {
        if (sandbox.get_signers()[index].get_master_fingerprint().empty()) {
            if (sandbox.get_occupied().contains(index)) {
                std::pair<time_t, std::string> ts_uid = sandbox.get_occupied().at(index);
                jstring uidStr = env->NewStringUTF(ts_uid.second.c_str());
                jobject occupiedSlot = env->NewObject(occupiedSlotClass, occupiedSlotConstructor,
                                                      static_cast<jlong>(ts_uid.first),
                                                      uidStr);
                env->DeleteLocalRef(uidStr);
                env->CallVoidMethod(occupiedSlots, addMethod, index, occupiedSlot);
                env->DeleteLocalRef(occupiedSlot);
            }
        }
    }
    // Check if miniscript template is not empty before calling get_named_signers and get_named_occupied
    std::string miniscript_template = sandbox.get_miniscript_template();
    jobject namedSignersMap = nullptr;
    jobject namedOccupiedMap = nullptr;
    
    if (!miniscript_template.empty()) {
        try {
            namedSignersMap = convert2JNamedSignersMap(env, sandbox.get_named_signers());
            namedOccupiedMap = convert2JNamedOccupiedMap(env, sandbox.get_named_occupied());
        } catch (const std::exception &e) {
            syslog(LOG_DEBUG, "[JNI] convert2JGroupSandbox error getting named data::%s", e.what());
            // Create empty maps as fallback
            namedSignersMap = convert2JNamedSignersMap(env, std::map<std::string, SingleSigner>{});
            namedOccupiedMap = convert2JNamedOccupiedMap(env, std::map<std::string, std::pair<time_t, std::string>>{});
        }
    } else {
        // Create empty maps when miniscript template is empty
        namedSignersMap = convert2JNamedSignersMap(env, std::map<std::string, SingleSigner>{});
        namedOccupiedMap = convert2JNamedOccupiedMap(env, std::map<std::string, std::pair<time_t, std::string>>{});
    }
    
    jobject platformKeyObj = nullptr;
    const auto &platformKey = sandbox.get_platform_key();
    if (platformKey.has_value()) {
        platformKeyObj = convert2JGroupPlatformKey(env, platformKey.value());
    }

    auto platformKeyIndex = sandbox.get_platform_key_index();
    jint jPlatformKeyIndex = platformKeyIndex.has_value() ? platformKeyIndex.value() : -1;

    jobject platformKeySlots = convert2JListString(env, sandbox.get_platform_key_slots());

    const auto &signers = sandbox.get_signers();
    jmethodID signersAddMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject signersList = env->NewObject(arrayListClass, arrayListConstructor);
    for (int i = 0; i < signers.size(); i++) {
        jobject jSigner = convert2JSigner(env, signers[i]);
        if (platformKeyIndex.has_value() && i == platformKeyIndex.value()) {
            jstring signerClassName = env->NewStringUTF("com/nunchuk/android/model/SingleSigner");
            jclass signerClazz = static_cast<jclass>(env->CallObjectMethod(
                    Initializer::get()->classLoader,
                    Initializer::get()->loadClassMethod,
                    signerClassName));
            env->DeleteLocalRef(signerClassName);
            env->CallVoidMethod(jSigner,
                    env->GetMethodID(signerClazz, "setType",
                            "(Lcom/nunchuk/android/type/SignerType;)V"),
                    convert2JSignerType(env, SignerType::PLATFORM));
            env->DeleteLocalRef(signerClazz);
        }
        env->CallBooleanMethod(signersList, signersAddMethod, jSigner);
        env->DeleteLocalRef(jSigner);
    }

    jstring jId = env->NewStringUTF(sandbox.get_id().c_str());
    jstring jReplaceWalletId = env->NewStringUTF(sandbox.get_replace_wallet_id().c_str());
    jstring jName = env->NewStringUTF(sandbox.get_name().c_str());
    jstring jUrl = env->NewStringUTF(sandbox.get_url().c_str());
    jstring jWalletId = env->NewStringUTF(sandbox.get_wallet_id().c_str());
    jstring jMiniscript = env->NewStringUTF(miniscript_template.c_str());

    jobject instance = env->NewObject(
            clazz,
            constructor,
            jId,
            jReplaceWalletId,
            jName,
            jUrl,
            sandbox.get_m(),
            sandbox.get_n(),
            convert2JAddressType(env, sandbox.get_address_type()),
            signersList,
            sandbox.is_finalized(),
            jWalletId,
            occupiedSlots,
            convert2JWalletType(env, sandbox.get_wallet_type()),
            jMiniscript,
            namedSignersMap,
            namedOccupiedMap,
            platformKeyObj,
            jPlatformKeyIndex,
            platformKeySlots
    );

    env->DeleteLocalRef(jId);
    env->DeleteLocalRef(jReplaceWalletId);
    env->DeleteLocalRef(jName);
    env->DeleteLocalRef(jUrl);
    env->DeleteLocalRef(jWalletId);
    env->DeleteLocalRef(jMiniscript);
    return instance;
}

jobject Deserializer::convert2JFreeGroupConfig(JNIEnv *env, const GroupConfig &config,
                                               const AddressType &addressType) {
    syslog(LOG_DEBUG, "[JNI] convert2JFreeGroupConfig()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GlobalGroupWalletConfig");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {

        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTotal", "(I)V"),
                            config.get_total());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setRemain", "(I)V"),
                            config.get_remain());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setMaxKey", "(I)V"),
                            config.get_max_keys(addressType));
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setRetentionDaysOptions",
                                                       "(Ljava/util/Set;)V"),
                            convert2JInts(env, config.get_retention_days_options()));
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JFreeGroupWalletConfig error::%s", e.what());
    }
    return instance;
}

jobject
Deserializer::convert2JGroupsSandbox(JNIEnv *env, const std::vector<GroupSandbox> &groupSandbox) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupsSandbox()");
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject arrayList = env->NewObject(arrayListClass, arrayListConstructor);
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");

    for (const auto &group: groupSandbox) {
        jobject jGroup = convert2JGroupSandbox(env, group);
        env->CallBooleanMethod(arrayList, arrayListAdd, jGroup);
        env->DeleteLocalRef(jGroup);
    }

    return arrayList;
}

jobject Deserializer::convert2JGroupMessage(JNIEnv *env, const nunchuk::GroupMessage &message) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupMessage()");
    jstring className = env->NewStringUTF("com/nunchuk/android/model/FreeGroupMessage");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "()V");
    jobject instance = env->NewObject(clazz, constructor);
    try {
        callSetString(env, instance, env->GetMethodID(clazz, "setId", "(Ljava/lang/String;)V"),
                      message.get_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setWalletId", "(Ljava/lang/String;)V"),
                      message.get_wallet_id().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setContent", "(Ljava/lang/String;)V"),
                      message.get_content().c_str());
        env->CallVoidMethod(instance, env->GetMethodID(clazz, "setTimestamp", "(J)V"),
                            static_cast<jlong>(message.get_ts()));
        callSetString(env, instance, env->GetMethodID(clazz, "setSender", "(Ljava/lang/String;)V"),
                      message.get_sender().c_str());
        callSetString(env, instance, env->GetMethodID(clazz, "setSigner", "(Ljava/lang/String;)V"),
                      message.get_signer().c_str());
    } catch (const std::exception &e) {
        syslog(LOG_DEBUG, "[JNI] convert2JGroupMessage error::%s", e.what());
    }
    return instance;
}

jobject Deserializer::convert2JGroupMessages(JNIEnv *env,
                                             const std::vector<nunchuk::GroupMessage> &messages) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);
    for (const GroupMessage &message: messages) {
        jobject element = convert2JGroupMessage(env, message);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }
    return arrayListInstance;
}

jobject Deserializer::convert2JGroupWalletConfig(JNIEnv *env, const GroupWalletConfig &config) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupWalletConfig()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/FreeGroupWalletConfig");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(ILcom/nunchuk/android/model/GroupPlatformKey;Ljava/lang/String;)V");

    jobject platformKeyObj = nullptr;
    const auto &platformKey = config.get_platform_key();
    if (platformKey.has_value()) {
        platformKeyObj = convert2JGroupPlatformKey(env, platformKey.value());
    }

    jstring fingerprint = env->NewStringUTF(config.get_platform_key_fingerprint().c_str());

    jobject instance = env->NewObject(clazz, constructor,
            config.get_chat_retention_days(),
            platformKeyObj,
            fingerprint);

    if (platformKeyObj != nullptr) env->DeleteLocalRef(platformKeyObj);
    env->DeleteLocalRef(fingerprint);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JWalletTemplate(JNIEnv *env, const WalletTemplate &wallet_template) {
    syslog(LOG_DEBUG, "[JNI] convert2JWalletTemplate()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk.android.type.WalletTemplate");
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from",
                                                    "(I)Lcom/nunchuk/android/type/WalletTemplate;");
    return env->CallStaticObjectMethod(clazz, staticMethod, (int) wallet_template);
}

jobject Deserializer::convert2JScriptNode(JNIEnv *env, const ScriptNode &node) {
    syslog(LOG_DEBUG, "[JNI] convert2JScriptNode()");
    jstring className = env->NewStringUTF("com/nunchuk/android/model/ScriptNode");
    jclass clazz = reinterpret_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                                  Initializer::get()->loadClassMethod,
                                                                  className));
    // Updated constructor signature to include TimeLock: (Ljava/util/List;Ljava/lang/String;Ljava/util/List;Ljava/util/List;I[BLcom/nunchuk/android/model/TimeLock;)V
    jmethodID constructor = env->GetMethodID(clazz,
                                             "<init>",
                                             "(Ljava/util/List;Ljava/lang/String;Ljava/util/List;Ljava/util/List;I[BLcom/nunchuk/android/model/TimeLock;)V");

    // Map ScriptNodeId to List<Integer>
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jclass integerClass = env->FindClass("java/lang/Integer");
    jmethodID integerConstructor = env->GetMethodID(integerClass, "<init>", "(I)V");
    jobject idList = env->NewObject(arrayListClass, arrayListConstructor);
    for (size_t idx : node.get_id()) {
        jobject integerObj = env->NewObject(integerClass, integerConstructor, static_cast<jint>(idx));
        env->CallBooleanMethod(idList, arrayListAdd, integerObj);
        env->DeleteLocalRef(integerObj);
    }

    jstring typeStr = env->NewStringUTF(ScriptNode::type_to_string(node.get_type()).c_str());
    jobject keysList = convert2JListString(env, node.get_keys());
    jobject subsList = convert2JScriptNodes(env, node.get_subs());
    if (subsList == nullptr) {
        // create an empty list to avoid null pointer in Kotlin
        jclass arrayListClass2 = env->FindClass("java/util/ArrayList");
        jmethodID constructorArr = env->GetMethodID(arrayListClass2, "<init>", "()V");
        subsList = env->NewObject(arrayListClass2, constructorArr);
    }
    jint kValue = static_cast<jint>(node.get_k());
    const std::vector<unsigned char>& dataVec = node.get_data();
    jbyteArray dataArray = env->NewByteArray(dataVec.size());
    if (!dataVec.empty()) {
        env->SetByteArrayRegion(dataArray, 0, dataVec.size(), reinterpret_cast<const jbyte*>(dataVec.data()));
    }

    // Extract timelock information for AFTER and OLDER types
    jobject timeLockObj = nullptr;
    if (node.get_type() == ScriptNode::Type::AFTER) {
        Timelock timelock = Timelock::FromK(true, node.get_k());
        timeLockObj = convert2JTimeLock(env, timelock);
    } else if (node.get_type() == ScriptNode::Type::OLDER) {
        Timelock timelock = Timelock::FromK(false, node.get_k());
        timeLockObj = convert2JTimeLock(env, timelock);
    }

    // Construct Kotlin ScriptNode object
    jobject instance = env->NewObject(clazz, constructor, idList, typeStr, keysList, subsList, kValue, dataArray, timeLockObj);
    // Cleanup
    env->DeleteLocalRef(typeStr);
    env->DeleteLocalRef(dataArray);
    env->DeleteLocalRef(idList);
    if (timeLockObj) {
        env->DeleteLocalRef(timeLockObj);
    }
    return instance;
}

jobject Deserializer::convert2JScriptNodes(JNIEnv *env, const std::vector<ScriptNode> &nodes) {
    static auto arrayListClass = static_cast<jclass>(env->NewGlobalRef(
            env->FindClass("java/util/ArrayList")));
    static jmethodID constructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayListInstance = env->NewObject(arrayListClass, constructor);

    for (const ScriptNode &node : nodes) {
        jobject element = convert2JScriptNode(env, node);
        env->CallBooleanMethod(arrayListInstance, addMethod, element);
        env->DeleteLocalRef(element);
    }

    return arrayListInstance;
}

jobject Deserializer::convert2JScriptNodeResult(JNIEnv *env, const ScriptNode &node, const std::vector<std::string> &keyPath) {
    syslog(LOG_DEBUG, "[JNI] convert2JScriptNodeResult()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/ScriptNodeResult");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "(Lcom/nunchuk/android/model/ScriptNode;Ljava/util/List;)V");

    jobject scriptNodeObj = convert2JScriptNode(env, node);
    jobject keyPathList = convert2JListString(env, keyPath);

    jobject instance = env->NewObject(clazz, constructor, scriptNodeObj, keyPathList);

    // Cleanup
    env->DeleteLocalRef(scriptNodeObj);
    env->DeleteLocalRef(keyPathList);

    return instance;
}

jobject Deserializer::convert2JMiniscriptTemplateResult(JNIEnv *env, const std::string &template_str, bool isValidTapscript, bool isValidPolicy, bool isValidMiniscriptTemplate) {
    syslog(LOG_DEBUG, "[JNI] convert2JMiniscriptTemplateResult()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/MiniscriptTemplateResult");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "(Ljava/lang/String;ZZZ)V");
    jstring jTemplate = env->NewStringUTF(template_str.c_str());
    jobject instance = env->NewObject(clazz, constructor, jTemplate, isValidTapscript, isValidPolicy, isValidMiniscriptTemplate);
    env->DeleteLocalRef(jTemplate);
    return instance;
}

jobject Deserializer::convert2JMiniscriptTimelockBased(JNIEnv *env, nunchuk::Timelock::Based based) {
    jstring className = env->NewStringUTF("com/nunchuk/android/type/MiniscriptTimelockBasedHelper");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from", "(I)Lcom/nunchuk/android/type/MiniscriptTimelockBased;");
    return env->CallStaticObjectMethod(clazz, staticMethod, static_cast<jint>(based));
}

jobject Deserializer::convert2JSigningPath(JNIEnv *env, const SigningPath &signingPath) {
    jclass signingPathClass = env->FindClass("com/nunchuk/android/model/SigningPath");
    jmethodID constructor = env->GetMethodID(signingPathClass, "<init>", "(Ljava/util/List;)V");
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jclass integerClass = env->FindClass("java/lang/Integer");
    jmethodID integerConstructor = env->GetMethodID(integerClass, "<init>", "(I)V");
    jobject outerList = env->NewObject(arrayListClass, arrayListConstructor);
    for (const auto &scriptNodeId : signingPath) {
        jobject innerList = env->NewObject(arrayListClass, arrayListConstructor);
        for (size_t idx : scriptNodeId) {
            jobject integerObj = env->NewObject(integerClass, integerConstructor, static_cast<jint>(idx));
            env->CallBooleanMethod(innerList, arrayListAdd, integerObj);
            env->DeleteLocalRef(integerObj);
        }
        env->CallBooleanMethod(outerList, arrayListAdd, innerList);
        env->DeleteLocalRef(innerList);
    }
    jobject signingPathObj = env->NewObject(signingPathClass, constructor, outerList);
    env->DeleteLocalRef(outerList);
    return signingPathObj;
}

jobject Deserializer::convert2JSigningPathAmountPairs(JNIEnv *env, const std::vector<std::pair<SigningPath, Amount>> &pairs) {
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject arrayList = env->NewObject(arrayListClass, arrayListConstructor);
    
    // Create Pair class using the correct class path for Kotlin
    jstring className = env->NewStringUTF("kotlin/Pair");
    jclass pairClass = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                                 Initializer::get()->loadClassMethod,
                                                                 className));
    env->DeleteLocalRef(className);
    
    if (pairClass == nullptr) {
        syslog(LOG_DEBUG, "[JNI] convert2JSigningPathAmountPairs: Could not find kotlin.Pair class");
        return arrayList; // Return empty list
    }
    
    jmethodID pairConstructor = env->GetMethodID(pairClass, "<init>", "(Ljava/lang/Object;Ljava/lang/Object;)V");
    if (pairConstructor == nullptr) {
        syslog(LOG_DEBUG, "[JNI] convert2JSigningPathAmountPairs: Could not find Pair constructor");
        return arrayList; // Return empty list
    }
    
    for (const auto &pair : pairs) {
        jobject signingPathObj = convert2JSigningPath(env, pair.first);
        jobject amountObj = convert2JAmount(env, pair.second);
        jobject pairObj = env->NewObject(pairClass, pairConstructor, signingPathObj, amountObj);
        env->CallBooleanMethod(arrayList, arrayListAdd, pairObj);
        env->DeleteLocalRef(signingPathObj);
        env->DeleteLocalRef(amountObj);
        env->DeleteLocalRef(pairObj);
    }
    return arrayList;
}

jobject Deserializer::convert2JMiniscriptTimelockType(JNIEnv *env, nunchuk::Timelock::Type type) {
    jstring className = env->NewStringUTF("com/nunchuk/android/type/MiniscriptTimelockTypeHelper");
    jclass clazz = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                             Initializer::get()->loadClassMethod,
                                                             className));
    env->DeleteLocalRef(className);
    jmethodID staticMethod = env->GetStaticMethodID(clazz, "from", "(I)Lcom/nunchuk/android/type/MiniscriptTimelockType;");
    return env->CallStaticObjectMethod(clazz, staticMethod, static_cast<jint>(type));
}

jobject Deserializer::convert2JTimeLock(JNIEnv *env, const nunchuk::Timelock &timeLock) {
    syslog(LOG_DEBUG, "[JNI] convert2JTimeLock()");
    jclass clazz = env->FindClass("com/nunchuk/android/model/TimeLock");
    jmethodID constructor = env->GetMethodID(clazz, "<init>", "(Lcom/nunchuk/android/type/MiniscriptTimelockBased;Lcom/nunchuk/android/type/MiniscriptTimelockType;J)V");

    jobject basedObj = convert2JMiniscriptTimelockBased(env, timeLock.based());
    jobject typeObj = convert2JMiniscriptTimelockType(env, timeLock.type());
    jlong valueVal = static_cast<jlong>(timeLock.value());

    jobject instance = env->NewObject(clazz, constructor, basedObj, typeObj, valueVal);

    // Cleanup
    env->DeleteLocalRef(basedObj);
    env->DeleteLocalRef(typeObj);

    return instance;
}

jobject Deserializer::convert2JPairLongMiniscriptTimelockBased(JNIEnv *env, const std::pair<int64_t, nunchuk::Timelock::Based> &pair) {
    jclass pairClass = env->FindClass("kotlin/Pair");
    jmethodID pairConstructor = env->GetMethodID(pairClass, "<init>", "(Ljava/lang/Object;Ljava/lang/Object;)V");

    // Create Long object for the first element
    jclass longClass = env->FindClass("java/lang/Long");
    jmethodID longConstructor = env->GetMethodID(longClass, "<init>", "(J)V");
    jobject longObj = env->NewObject(longClass, longConstructor, static_cast<jlong>(pair.first));

    // Create MiniscriptTimelockBased object for the second element
    jobject timelockBasedObj = convert2JMiniscriptTimelockBased(env, pair.second);

    // Create Pair object
    jobject pairObj = env->NewObject(pairClass, pairConstructor, longObj, timelockBasedObj);

    // Cleanup
    env->DeleteLocalRef(longObj);
    env->DeleteLocalRef(timelockBasedObj);

    return pairObj;
}

jobject Deserializer::convert2JNamedSignersMap(JNIEnv *env, const std::map<std::string, SingleSigner> &namedSigners) {
    syslog(LOG_DEBUG, "[JNI] convert2JNamedSignersMap()");
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jmethodID hashMapConstructor = env->GetMethodID(hashMapClass, "<init>", "()V");
    jobject hashMap = env->NewObject(hashMapClass, hashMapConstructor);
    jmethodID putMethod = env->GetMethodID(hashMapClass, "put", "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");

    for (const auto& pair : namedSigners) {
        jobject key = env->NewStringUTF(pair.first.c_str());
        jobject value = convert2JSigner(env, pair.second);
        env->CallObjectMethod(hashMap, putMethod, key, value);
        env->DeleteLocalRef(key);
        env->DeleteLocalRef(value);
    }
    return hashMap;
}

jobject Deserializer::convert2JNamedOccupiedMap(JNIEnv *env, const std::map<std::string, std::pair<time_t, std::string>> &namedOccupied) {
    syslog(LOG_DEBUG, "[JNI] convert2JNamedOccupiedMap()");
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jmethodID hashMapConstructor = env->GetMethodID(hashMapClass, "<init>", "()V");
    jobject hashMap = env->NewObject(hashMapClass, hashMapConstructor);
    jmethodID putMethod = env->GetMethodID(hashMapClass, "put", "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");

    // Create Pair class using the correct class path for Kotlin
    jstring className = env->NewStringUTF("kotlin/Pair");
    jclass pairClass = static_cast<jclass>(env->CallObjectMethod(Initializer::get()->classLoader,
                                                                 Initializer::get()->loadClassMethod,
                                                                 className));
    env->DeleteLocalRef(className);
    
    if (pairClass == nullptr) {
        syslog(LOG_DEBUG, "[JNI] convert2JNamedOccupiedMap: Could not find kotlin.Pair class");
        return hashMap; // Return empty map
    }
    
    jmethodID pairConstructor = env->GetMethodID(pairClass, "<init>", "(Ljava/lang/Object;Ljava/lang/Object;)V");
    if (pairConstructor == nullptr) {
        syslog(LOG_DEBUG, "[JNI] convert2JNamedOccupiedMap: Could not find Pair constructor");
        return hashMap; // Return empty map
    }

    for (const auto& pair : namedOccupied) {
        jobject key = env->NewStringUTF(pair.first.c_str());
        jobject first = convert2JLong(env, static_cast<int64_t>(pair.second.first));
        jobject second = env->NewStringUTF(pair.second.second.c_str());
        jobject pairObject = env->NewObject(pairClass, pairConstructor, first, second);
        env->CallObjectMethod(hashMap, putMethod, key, pairObject);
        env->DeleteLocalRef(key);
        env->DeleteLocalRef(first);
        env->DeleteLocalRef(second);
        env->DeleteLocalRef(pairObject);
    }
    return hashMap;
}

jobject Deserializer::convert2JKeySetStatusSingle(JNIEnv *env, const KeysetStatus &keySetStatus) {
    jclass keySetStatusClass = env->FindClass("com/nunchuk/android/model/KeySetStatus");
    jmethodID keySetStatusConstructor = env->GetMethodID(keySetStatusClass, "<init>", "()V");
    jmethodID setStatusMethod = env->GetMethodID(keySetStatusClass, "setStatus", "(Lcom/nunchuk/android/type/TransactionStatus;)V");
    jmethodID setSignerStatusMethod = env->GetMethodID(keySetStatusClass, "setSignerStatus", "(Ljava/util/Map;)V");
    jobject keySetStatusInstance = env->NewObject(keySetStatusClass, keySetStatusConstructor);

    env->CallVoidMethod(keySetStatusInstance, setStatusMethod,
                        convert2JTransactionStatus(env, keySetStatus.first));
    env->CallVoidMethod(keySetStatusInstance, setSignerStatusMethod,
                        convert2JStringBooleanMap(env, keySetStatus.second));
    return keySetStatusInstance;
}

jobject Deserializer::convert2JCoinsGroup(JNIEnv *env, const CoinsGroup &group) {
    // Resolve Kotlin CoinsGroup class and constructor
    jclass coinsGroupClass = env->FindClass("com/nunchuk/android/model/CoinsGroup");
    if (coinsGroupClass == nullptr) return nullptr;
    jmethodID ctor = env->GetMethodID(coinsGroupClass, "<init>", "(Ljava/util/List;JJ)V");
    if (ctor == nullptr) return nullptr;

    // Convert fields
    jobject jCoins = convert2JUnspentOutputs(env, group.first);
    jlong jStart = static_cast<jlong>(group.second.first);
    jlong jEnd = static_cast<jlong>(group.second.second);

    // Create Kotlin object
    return env->NewObject(coinsGroupClass, ctor, jCoins, jStart, jEnd);
}

jobject Deserializer::convert2JCoinsGroups(JNIEnv *env, const std::vector<CoinsGroup> &groups) {
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListCtor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    jobject list = env->NewObject(arrayListClass, arrayListCtor);

    for (const auto &g : groups) {
        jobject jg = convert2JCoinsGroup(env, g);
        env->CallBooleanMethod(list, arrayListAdd, jg);
        env->DeleteLocalRef(jg);
    }
    return list;
}

jobject Deserializer::convert2JReusedAddresses(
        JNIEnv *env,
        const std::map<std::string, std::pair<std::vector<UnspentOutput>, bool>> &addresses) {
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    if (arrayListClass == nullptr) return nullptr;
    jmethodID arrayListCtor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    if (arrayListCtor == nullptr || arrayListAdd == nullptr) return nullptr;
    jobject list = env->NewObject(arrayListClass, arrayListCtor);
    if (list == nullptr) return nullptr;

    jclass reusedAddressClass = env->FindClass("com/nunchuk/android/model/ReusedAddress");
    if (reusedAddressClass == nullptr) return nullptr;
    jmethodID ctor = env->GetMethodID(reusedAddressClass, "<init>", "(Ljava/lang/String;Ljava/util/List;Z)V");
    if (ctor == nullptr) return nullptr;
    for (const auto &entry : addresses) {
        // convert2JUnspentOutput leaves several local refs per coin; a frame per address
        // keeps the local reference table bounded for wallets with many reused coins.
        if (env->PushLocalFrame(64) != 0) return nullptr;
        jstring jAddress = env->NewStringUTF(entry.first.c_str());
        jobject jCoins = jAddress == nullptr ? nullptr : convert2JUnspentOutputs(env, entry.second.first);
        jobject jReused = jCoins == nullptr ? nullptr : env->NewObject(
                reusedAddressClass, ctor, jAddress, jCoins,
                static_cast<jboolean>(entry.second.second));
        if (jReused != nullptr) {
            env->CallBooleanMethod(list, arrayListAdd, jReused);
        }
        env->PopLocalFrame(nullptr);
        if (jReused == nullptr || env->ExceptionCheck()) return nullptr;
    }
    env->DeleteLocalRef(reusedAddressClass);
    env->DeleteLocalRef(arrayListClass);
    return list;
}

jobject Deserializer::convert2JGroupSpendingLimit(JNIEnv *env, const GroupSpendingLimit &limit) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupSpendingLimit()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupSpendingLimit");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Lcom/nunchuk/android/type/GroupSpendingLimitInterval;Ljava/lang/String;Ljava/lang/String;)V");

    jclass helperClazz = Initializer::get()->getClass(env, "com/nunchuk/android/type/GroupSpendingLimitIntervalHelper");
    jmethodID fromMethod = env->GetStaticMethodID(helperClazz, "from",
                                                   "(I)Lcom/nunchuk/android/type/GroupSpendingLimitInterval;");
    jobject intervalObj = env->CallStaticObjectMethod(helperClazz, fromMethod,
                                                      (int) limit.get_interval());
    jstring amount = env->NewStringUTF(limit.get_amount().c_str());
    jstring currency = env->NewStringUTF(limit.get_currency().c_str());

    jobject instance = env->NewObject(clazz, constructor, intervalObj, amount, currency);

    env->DeleteLocalRef(intervalObj);
    env->DeleteLocalRef(helperClazz);
    env->DeleteLocalRef(amount);
    env->DeleteLocalRef(currency);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupPlatformKeyPolicy(JNIEnv *env,
                                                       const GroupPlatformKeyPolicy &policy) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupPlatformKeyPolicy()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupPlatformKeyPolicy");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(ZILcom/nunchuk/android/model/GroupSpendingLimit;)V");

    jobject limitObj = nullptr;
    const auto &spendingLimit = policy.get_spending_limit();
    if (spendingLimit.has_value()) {
        limitObj = convert2JGroupSpendingLimit(env, spendingLimit.value());
    }

    jobject instance = env->NewObject(clazz, constructor,
            policy.get_auto_broadcast_transaction(),
            policy.get_signing_delay_seconds(),
            limitObj);

    if (limitObj != nullptr) env->DeleteLocalRef(limitObj);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupPlatformKeySignerPolicy(JNIEnv *env,
                                                             const GroupPlatformKeySignerPolicy &policy) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupPlatformKeySignerPolicy()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupPlatformKeySignerPolicy");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Ljava/lang/String;Lcom/nunchuk/android/model/GroupPlatformKeyPolicy;)V");

    jstring fingerprint = env->NewStringUTF(policy.get_master_fingerprint().c_str());
    jobject policyObj = convert2JGroupPlatformKeyPolicy(env, policy.get_policy());

    jobject instance = env->NewObject(clazz, constructor, fingerprint, policyObj);

    env->DeleteLocalRef(fingerprint);
    env->DeleteLocalRef(policyObj);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupPlatformKeyPolicies(JNIEnv *env,
                                                         const GroupPlatformKeyPolicies &policies) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupPlatformKeyPolicies()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupPlatformKeyPolicies");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Lcom/nunchuk/android/model/GroupPlatformKeyPolicy;Ljava/util/List;)V");

    jobject globalObj = nullptr;
    const auto &global = policies.get_global();
    if (global.has_value()) {
        globalObj = convert2JGroupPlatformKeyPolicy(env, global.value());
    }

    const auto &signers = policies.get_signers();
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject arrayList = env->NewObject(arrayListClass, arrayListConstructor);
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    for (const auto &signer : signers) {
        jobject signerObj = convert2JGroupPlatformKeySignerPolicy(env, signer);
        env->CallBooleanMethod(arrayList, arrayListAdd, signerObj);
        env->DeleteLocalRef(signerObj);
    }

    jobject instance = env->NewObject(clazz, constructor, globalObj, arrayList);

    if (globalObj != nullptr) env->DeleteLocalRef(globalObj);
    env->DeleteLocalRef(arrayList);
    env->DeleteLocalRef(arrayListClass);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupPlatformKey(JNIEnv *env, const GroupPlatformKey &key) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupPlatformKey()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupPlatformKey");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Lcom/nunchuk/android/model/GroupPlatformKeyPolicies;)V");

    jobject policiesObj = convert2JGroupPlatformKeyPolicies(env, key.get_policies());
    jobject instance = env->NewObject(clazz, constructor, policiesObj);

    env->DeleteLocalRef(policiesObj);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupDummyTransactionSignature(JNIEnv *env,
                                                               const GroupDummyTransactionSignature &sig) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupDummyTransactionSignature()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupDummyTransactionSignature");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Ljava/lang/String;Ljava/lang/String;)V");

    jstring fingerprint = env->NewStringUTF(sig.get_master_fingerprint().c_str());
    jstring signature = env->NewStringUTF(sig.get_signature().c_str());

    jobject instance = env->NewObject(clazz, constructor, fingerprint, signature);

    env->DeleteLocalRef(fingerprint);
    env->DeleteLocalRef(signature);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupDummyTransactionPayload(
        JNIEnv *env, const GroupDummyTransactionPayload &data) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupDummyTransactionPayload()");
    jclass clazz = Initializer::get()->getClass(env,
            "com/nunchuk/android/model/GroupDummyTransactionPayload");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Lcom/nunchuk/android/model/GroupPlatformKeyPolicies;Lcom/nunchuk/android/model/GroupPlatformKeyPolicies;)V");

    jobject oldPolicies = convert2JGroupPlatformKeyPolicies(env, data.get_old_policies());
    jobject newPolicies = convert2JGroupPlatformKeyPolicies(env, data.get_new_policies());

    jobject instance = env->NewObject(clazz, constructor, oldPolicies, newPolicies);

    env->DeleteLocalRef(oldPolicies);
    env->DeleteLocalRef(newPolicies);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupDummyTransaction(JNIEnv *env,
                                                      const GroupDummyTransaction &tx) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupDummyTransaction()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupDummyTransaction");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Ljava/lang/String;Ljava/lang/String;"
            "Lcom/nunchuk/android/type/GroupDummyTransactionType;"
            "Lcom/nunchuk/android/type/GroupDummyTransactionStatus;"
            "Lcom/nunchuk/android/model/GroupDummyTransactionPayload;"
            "IILjava/lang/String;Ljava/util/List;J)V");

    jstring id = env->NewStringUTF(tx.get_id().c_str());
    jstring walletId = env->NewStringUTF(tx.get_wallet_id().c_str());

    jclass typeHelperClazz = Initializer::get()->getClass(env,
            "com/nunchuk/android/type/GroupDummyTransactionTypeHelper");
    jmethodID typeFromMethod = env->GetStaticMethodID(typeHelperClazz, "from",
            "(I)Lcom/nunchuk/android/type/GroupDummyTransactionType;");
    jobject typeObj = env->CallStaticObjectMethod(typeHelperClazz, typeFromMethod,
                                                   (int) tx.get_type());

    jclass statusHelperClazz = Initializer::get()->getClass(env,
            "com/nunchuk/android/type/GroupDummyTransactionStatusHelper");
    jmethodID statusFromMethod = env->GetStaticMethodID(statusHelperClazz, "from",
            "(I)Lcom/nunchuk/android/type/GroupDummyTransactionStatus;");
    jobject statusObj = env->CallStaticObjectMethod(statusHelperClazz, statusFromMethod,
                                                     (int) tx.get_status());

    jobject payloadObj = nullptr;
    const auto &payload = tx.get_payload();
    if (payload.has_value()) {
        payloadObj = convert2JGroupDummyTransactionPayload(env, payload.value());
    }

    jstring requestBody = env->NewStringUTF(tx.get_request_body().c_str());

    // signatures list
    const auto &signatures = tx.get_signatures();
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject sigList = env->NewObject(arrayListClass, arrayListConstructor);
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    for (const auto &sig : signatures) {
        jobject sigObj = convert2JGroupDummyTransactionSignature(env, sig);
        env->CallBooleanMethod(sigList, arrayListAdd, sigObj);
        env->DeleteLocalRef(sigObj);
    }

    jobject instance = env->NewObject(clazz, constructor,
            id, walletId, typeObj, statusObj, payloadObj,
            tx.get_required_signatures(), tx.get_pending_signatures(),
            requestBody, sigList, (jlong) tx.get_created_at());

    env->DeleteLocalRef(id);
    env->DeleteLocalRef(walletId);
    env->DeleteLocalRef(typeObj);
    env->DeleteLocalRef(typeHelperClazz);
    env->DeleteLocalRef(statusObj);
    env->DeleteLocalRef(statusHelperClazz);
    if (payloadObj != nullptr) env->DeleteLocalRef(payloadObj);
    env->DeleteLocalRef(requestBody);
    env->DeleteLocalRef(sigList);
    env->DeleteLocalRef(arrayListClass);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupDummyTransactions(JNIEnv *env,
                                                       const std::vector<GroupDummyTransaction> &txs) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupDummyTransactions()");
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject arrayList = env->NewObject(arrayListClass, arrayListConstructor);
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    for (const auto &tx : txs) {
        jobject txObj = convert2JGroupDummyTransaction(env, tx);
        env->CallBooleanMethod(arrayList, arrayListAdd, txObj);
        env->DeleteLocalRef(txObj);
    }
    env->DeleteLocalRef(arrayListClass);
    return arrayList;
}

jobject Deserializer::convert2JGroupPlatformKeyPolicyUpdateRequirement(
        JNIEnv *env, const GroupPlatformKeyPolicyUpdateRequirement &req) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupPlatformKeyPolicyUpdateRequirement()");
    jclass clazz = Initializer::get()->getClass(env,
            "com/nunchuk/android/model/GroupPlatformKeyPolicyUpdateRequirement");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(ZIZLcom/nunchuk/android/model/GroupDummyTransaction;)V");

    jobject dummyTxObj = nullptr;
    const auto &dummyTx = req.get_dummy_transaction();
    if (dummyTx.has_value()) {
        dummyTxObj = convert2JGroupDummyTransaction(env, dummyTx.value());
    }

    jobject instance = env->NewObject(clazz, constructor,
            req.get_success(), req.get_delay_apply_in_seconds(),
            req.requires_dummy_transaction(), dummyTxObj);

    if (dummyTxObj != nullptr) env->DeleteLocalRef(dummyTxObj);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupWalletAlertPayload(JNIEnv *env, const GroupWalletAlertPayload &payload) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupWalletAlertPayload()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupWalletAlertPayload");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Ljava/lang/String;Ljava/lang/String;)V");

    jstring dummyTxId = env->NewStringUTF(payload.get_dummy_transaction_id().c_str());
    jstring replacementGroupId = env->NewStringUTF(payload.get_replacement_group_id().c_str());

    jobject instance = env->NewObject(clazz, constructor, dummyTxId, replacementGroupId);

    env->DeleteLocalRef(dummyTxId);
    env->DeleteLocalRef(replacementGroupId);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupWalletAlert(JNIEnv *env, const GroupWalletAlert &alert) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupWalletAlert()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupWalletAlert");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Ljava/lang/String;Lcom/nunchuk/android/type/GroupWalletAlertType;"
            "ZLjava/lang/String;Ljava/lang/String;Lcom/nunchuk/android/model/GroupWalletAlertPayload;J)V");

    jstring id = env->NewStringUTF(alert.get_id().c_str());

    jclass helperClazz = Initializer::get()->getClass(env, "com/nunchuk/android/type/GroupWalletAlertTypeHelper");
    jmethodID fromMethod = env->GetStaticMethodID(helperClazz, "from",
            "(I)Lcom/nunchuk/android/type/GroupWalletAlertType;");
    jobject typeObj = env->CallStaticObjectMethod(helperClazz, fromMethod,
                                                   (int) alert.get_type());

    jstring title = env->NewStringUTF(alert.get_title().c_str());
    jstring body = env->NewStringUTF(alert.get_body().c_str());

    jobject payloadObj = nullptr;
    const auto &payload = alert.get_payload();
    if (payload.has_value()) {
        payloadObj = convert2JGroupWalletAlertPayload(env, payload.value());
    }

    jobject instance = env->NewObject(clazz, constructor,
            id, typeObj, alert.get_viewable(), title, body, payloadObj,
            (jlong) alert.get_created_at());

    env->DeleteLocalRef(id);
    env->DeleteLocalRef(typeObj);
    env->DeleteLocalRef(helperClazz);
    env->DeleteLocalRef(title);
    env->DeleteLocalRef(body);
    if (payloadObj != nullptr) env->DeleteLocalRef(payloadObj);
    env->DeleteLocalRef(clazz);
    return instance;
}

jobject Deserializer::convert2JGroupWalletAlerts(JNIEnv *env,
                                                  const std::vector<GroupWalletAlert> &alerts) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupWalletAlerts()");
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jmethodID arrayListConstructor = env->GetMethodID(arrayListClass, "<init>", "()V");
    jobject arrayList = env->NewObject(arrayListClass, arrayListConstructor);
    jmethodID arrayListAdd = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");
    for (const auto &alert : alerts) {
        jobject alertObj = convert2JGroupWalletAlert(env, alert);
        env->CallBooleanMethod(arrayList, arrayListAdd, alertObj);
        env->DeleteLocalRef(alertObj);
    }
    env->DeleteLocalRef(arrayListClass);
    return arrayList;
}

jobject Deserializer::convert2JGroupTransactionState(JNIEnv *env,
                                                      const GroupTransactionState &state) {
    syslog(LOG_DEBUG, "[JNI] convert2JGroupTransactionState()");
    jclass clazz = Initializer::get()->getClass(env, "com/nunchuk/android/model/GroupTransactionState");
    jmethodID constructor = env->GetMethodID(clazz, "<init>",
            "(Lcom/nunchuk/android/type/GroupTransactionStatus;Ljava/lang/String;J)V");

    jclass helperClazz = Initializer::get()->getClass(env,
            "com/nunchuk/android/type/GroupTransactionStatusHelper");
    jmethodID fromMethod = env->GetStaticMethodID(helperClazz, "from",
            "(I)Lcom/nunchuk/android/type/GroupTransactionStatus;");
    jobject statusObj = env->CallStaticObjectMethod(helperClazz, fromMethod,
                                                     (int) state.get_status());

    jstring message = env->NewStringUTF(state.get_message().c_str());

    jobject instance = env->NewObject(clazz, constructor,
            statusObj, message, (jlong) state.get_cosign_at());

    env->DeleteLocalRef(statusObj);
    env->DeleteLocalRef(helperClazz);
    env->DeleteLocalRef(message);
    env->DeleteLocalRef(clazz);
    return instance;
}

jstring Deserializer::convert2JAssetIdHex(JNIEnv *env, const AssetId &assetId) {
    static const char hexmap[] = "0123456789abcdef";
    std::string hex;
    hex.reserve(assetId.size() * 2);
    for (unsigned char c: assetId) {
        hex.push_back(hexmap[c >> 4]);
        hex.push_back(hexmap[c & 0x0f]);
    }
    return env->NewStringUTF(hex.c_str());
}

jobject Deserializer::convert2JAssetAmountMap(JNIEnv *env, const std::map<AssetId, Amount> &assets) {
    jclass mapClass = env->FindClass("java/util/HashMap");
    jmethodID constructor = env->GetMethodID(mapClass, "<init>", "()V");
    jmethodID putMethod = env->GetMethodID(mapClass, "put",
                                           "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");
    jobject map = env->NewObject(mapClass, constructor);
    for (const auto &kv: assets) {
        jstring key = convert2JAssetIdHex(env, kv.first);
        jobject val = convert2JAmount(env, kv.second);
        jobject prev = env->CallObjectMethod(map, putMethod, key, val);
        if (prev != nullptr) env->DeleteLocalRef(prev);
        env->DeleteLocalRef(key);
        env->DeleteLocalRef(val);
    }
    return map;
}
