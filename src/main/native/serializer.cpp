#include <cstring>
#include <jni.h>
#include <syslog.h>
#include <nunchuk.h>
#include <nunchukmatrix.h>
#include "string-wrapper.h"
#include "serializer.h"
#include "utils/ndef.hpp"

using namespace nunchuk;
using namespace nunchuk::ndef;

WalletType Serializer::convert2CWalletType(jint ordinal) {
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CWalletType]ordinal:: %d", ordinal);
    WalletType type;
    switch (ordinal) {
        case 0:
            type = WalletType::SINGLE_SIG;
            break;
        case 1:
            type = WalletType::MULTI_SIG;
            break;
        case 2:
            type = WalletType::ESCROW;
            break;
        case 3:
            type = WalletType::MINISCRIPT;
            break;
        case 4:
            type = WalletType::LIQUID;
            break;
        default:
            type = WalletType::ESCROW;
            break;
    }
    return type;
}

AddressType Serializer::convert2CAddressType(jint ordinal) {
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CAddressType]ordinal:: %d", ordinal);
    AddressType type;
    switch (ordinal) {
        case 0:
            type = AddressType::ANY;
            break;
        case 1:
            type = AddressType::LEGACY;
            break;
        case 2:
            type = AddressType::NESTED_SEGWIT;
            break;
        case 3:
            type = AddressType::NATIVE_SEGWIT;
            break;
        case 4:
            type = AddressType::TAPROOT;
            break;
        default:
            type = AddressType::NATIVE_SEGWIT;
            break;
    }
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CAddressType]type:: %d", type);
    return type;
}

SignerType Serializer::convert2CSignerType(JNIEnv *env, jobject singerType) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/SignerType");
    jmethodID method = env->GetMethodID(clazz, "ordinal", "()I");
    jint ordinal = env->CallIntMethod(singerType, method);
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CSignerType]ordinal:: %d", ordinal);
    SignerType type;
    switch (ordinal) {
        case 1:
            type = SignerType::HARDWARE;
            break;
        case 2:
            type = SignerType::AIRGAP;
            break;
        case 3:
            type = SignerType::SOFTWARE;
            break;
        case 4:
            type = SignerType::FOREIGN_SOFTWARE;
            break;
        case 5:
            type = SignerType::NFC;
            break;
        case 6:
            type = SignerType::COLDCARD_NFC;
            break;
        case 7:
            type = SignerType::SERVER;
            break;
        case 8:
            type = SignerType::PORTAL_NFC;
            break;
        case 9:
            type = SignerType::PLATFORM;
            break;
        case 10:
            type = SignerType::SATOCHIP_NFC;
            break;
        default:
            type = SignerType::UNKNOWN;
            break;
    }
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CSignerType]type:: %d", type);
    return type;
}

SignerTag Serializer::convert2CSignerTag(JNIEnv *env, jobject tag) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/SignerTag");
    jmethodID method = env->GetMethodID(clazz, "ordinal", "()I");
    jint ordinal = env->CallIntMethod(tag, method);
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CSignerTag]ordinal:: %d", ordinal);
    SignerTag type;
    switch (ordinal) {
        case 0:
            type = SignerTag::INHERITANCE;
            break;
        case 1:
            type = SignerTag::KEYSTONE;
            break;
        case 2:
            type = SignerTag::JADE;
            break;
        case 3:
            type = SignerTag::PASSPORT;
            break;
        case 4:
            type = SignerTag::SEEDSIGNER;
            break;
        case 5:
            type = SignerTag::COLDCARD;
            break;
        case 6:
            type = SignerTag::TREZOR;
            break;
        case 7:
            type = SignerTag::LEDGER;
            break;
        case 8:
            type = SignerTag::BITBOX;
            break;
        case 9:
            type = SignerTag::KEEPKEY;
            break;
        case 10:
            type = SignerTag::KRUX;
            break;
        default:
            type = SignerTag::INHERITANCE;
            break;
    }
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CSignerTag]type:: %d", type);
    return type;
}

std::vector<SignerTag> Serializer::convert2CSignerTags(JNIEnv *env, jobject tags) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(tags, sizeMethod);
    std::vector<SignerTag> result;
    for (jint i = 0; i < size; i++) {
        auto item = (jobject) env->CallObjectMethod(tags, getMethod, i);
        const SignerTag singleSigner = Serializer::convert2CSignerTag(env, item);
        result.push_back(singleSigner);
    }
    return result;
}

Chain Serializer::convert2CChain(jint ordinal) {
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CChain]ordinal:: %d", ordinal);
    Chain chain;
    switch (ordinal) {
        case 0:
            chain = Chain::MAIN;
            break;
        case 1:
            chain = Chain::TESTNET;
            break;
        case 2:
            chain = Chain::SIGNET;
            break;
        default:
            chain = Chain::REGTEST;
            break;
    }
    return chain;
}

DescriptorPath Serializer::convert2CDescriptorPath(jint ordinal) {
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CDescriptorPath]ordinal:: %d", ordinal);
    DescriptorPath path;
    switch (ordinal) {
        case 0:
            path = DescriptorPath::ANY;
            break;
        case 1:
            path = DescriptorPath::INTERNAL_ALL;
            break;
        case 2:
            path = DescriptorPath::INTERNAL_PUBKEY;
            break;
        case 3:
            path = DescriptorPath::INTERNAL_XPUB;
            break;
        case 4:
            path = DescriptorPath::EXTERNAL_ALL;
            break;
        case 5:
            path = DescriptorPath::EXTERNAL_PUBKEY;
            break;
        case 6:
            path = DescriptorPath::EXTERNAL_XPUB;
            break;
        case 7:
            path = DescriptorPath::TEMPLATE;
            break;
        case 8:
            path = DescriptorPath::EXTERNAL_INTERNAL;
            break;
        default:
            path = DescriptorPath::ANY;
            break;
    }
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CDescriptorPath]path:: %d", path);
    return path;
}

BackendType Serializer::convert2CBackendType(jint ordinal) {
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CBackendType]ordinal:: %d", ordinal);
    return ordinal == 0 ? BackendType::ELECTRUM : BackendType::CORERPC;
}

ExportFormat Serializer::convert2CExportFormat(jint ordinal) {
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CExportFormat]ordinal:: %d", ordinal);
    ExportFormat format;
    switch (ordinal) {
        case 0:
            format = ExportFormat::DB;
            break;
        case 1:
            format = ExportFormat::DESCRIPTOR;
            break;
        case 2:
            format = ExportFormat::COLDCARD;
            break;
        case 3:
            format = ExportFormat::COBO;
            break;
        case 4:
            format = ExportFormat::CSV;
            break;
        case 5:
            format = ExportFormat::BSMS;
            break;
        case 6:
            format = ExportFormat::DESCRIPTOR_EXTERNAL_ALL;
            break;
        case 7:
            format = ExportFormat::DESCRIPTOR_EXTERNAL_INTERNAL;
            break;
        default:
            format = ExportFormat::BSMS;
            break;
    }
    return format;
}

std::vector<std::string> Serializer::convert2CListString(JNIEnv *env, jobject values) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(values, sizeMethod);
    std::vector<std::string> result;
    for (jint i = 0; i < size; i++) {
        auto item = (jstring) env->CallObjectMethod(values, getMethod, i);
        auto value = StringWrapper(env, item);
        result.emplace_back(value);
    }
    return result;
}

std::vector<int> Serializer::convert2CListInt(JNIEnv *env, jobject values) {
    jclass cList = env->FindClass("java/util/List");
    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");
    jint size = env->CallIntMethod(values, sizeMethod);

    std::vector<int> result;
    result.reserve(size);

    jclass integerClass = env->FindClass("java/lang/Integer");
    jmethodID intValueMethod = env->GetMethodID(integerClass, "intValue", "()I");
    for (jint i = 0; i < size; i++) {
        jobject item = env->CallObjectMethod(values, getMethod, i);
        jint intValue = env->CallIntMethod(item, intValueMethod);
        result.push_back(intValue);
        env->DeleteLocalRef(item);
    }

    return result;
}

std::vector<int> Serializer::convert2CSetInt(JNIEnv *env, jobject values) {
    jclass cSet = env->FindClass("java/util/Set");
    jmethodID sizeMethod = env->GetMethodID(cSet, "size", "()I");
    jmethodID toArrayMethod = env->GetMethodID(cSet, "toArray", "()[Ljava/lang/Object;");
    jint size = env->CallIntMethod(values, sizeMethod);
    jobjectArray array = (jobjectArray) env->CallObjectMethod(values, toArrayMethod);
    std::vector<int> result;
    jclass cInteger = env->FindClass("java/lang/Integer");
    jmethodID intValueMethod = env->GetMethodID(cInteger, "intValue", "()I");
    for (jint i = 0; i < size; i++) {
        jobject item = env->GetObjectArrayElement(array, i);
        jint value = env->CallIntMethod(item, intValueMethod);
        result.push_back(value);
        env->DeleteLocalRef(item);
    }
    return result;
}

std::map<std::string, SingleSigner> Serializer::convert2CSignerMap(JNIEnv *env, jobject signer_map) {
    jclass cMap = env->FindClass("java/util/Map");
    jmethodID entrySetMethod = env->GetMethodID(cMap, "entrySet", "()Ljava/util/Set;");
    jobject entrySet = env->CallObjectMethod(signer_map, entrySetMethod);

    jclass cSet = env->FindClass("java/util/Set");
    jmethodID iteratorMethod = env->GetMethodID(cSet, "iterator", "()Ljava/util/Iterator;");
    jobject iterator = env->CallObjectMethod(entrySet, iteratorMethod);

    jclass cIterator = env->FindClass("java/util/Iterator");
    jmethodID hasNextMethod = env->GetMethodID(cIterator, "hasNext", "()Z");
    jmethodID nextMethod = env->GetMethodID(cIterator, "next", "()Ljava/lang/Object;");

    jclass cMapEntry = env->FindClass("java/util/Map$Entry");
    jmethodID getKeyMethod = env->GetMethodID(cMapEntry, "getKey", "()Ljava/lang/Object;");
    jmethodID getValueMethod = env->GetMethodID(cMapEntry, "getValue", "()Ljava/lang/Object;");

    std::map<std::string, SingleSigner> result;
    while (env->CallBooleanMethod(iterator, hasNextMethod)) {
        jobject entry = env->CallObjectMethod(iterator, nextMethod);
        jstring key = (jstring) env->CallObjectMethod(entry, getKeyMethod);
        jobject value = env->CallObjectMethod(entry, getValueMethod);

        const char* keyStr = env->GetStringUTFChars(key, nullptr);
        SingleSigner signer = convert2CSigner(env, value);
        result[keyStr] = signer;
        env->ReleaseStringUTFChars(key, keyStr);
    }
    return result;
}

SingleSigner Serializer::convert2CSigner(JNIEnv *env, jobject signer) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/SingleSigner");

    jfieldID fieldName = env->GetFieldID(clazz, "name", "Ljava/lang/String;");
    auto nameVal = (jstring) env->GetObjectField(signer, fieldName);
    const char *name = env->GetStringUTFChars(nameVal, nullptr);

    jfieldID fieldXpub = env->GetFieldID(clazz, "xpub", "Ljava/lang/String;");
    auto xpubVal = (jstring) env->GetObjectField(signer, fieldXpub);
    const char *xpub = env->GetStringUTFChars(xpubVal, nullptr);

    jfieldID fieldPublicKey = env->GetFieldID(clazz, "publicKey", "Ljava/lang/String;");
    auto publicKeyVal = (jstring) env->GetObjectField(signer, fieldPublicKey);
    const char *public_key = env->GetStringUTFChars(publicKeyVal, nullptr);

    jfieldID fieldDerivationPath = env->GetFieldID(clazz, "derivationPath", "Ljava/lang/String;");
    auto derivationPathVal = (jstring) env->GetObjectField(signer, fieldDerivationPath);
    const char *derivation_path = env->GetStringUTFChars(derivationPathVal, nullptr);

    // Get external_internal_index from Kotlin Pair
    jfieldID fieldExternalInternalIndex = env->GetFieldID(clazz, "externalInternalIndex", "Lkotlin/Pair;");
    jobject externalInternalIndexVal = env->GetObjectField(signer, fieldExternalInternalIndex);
    std::pair<int, int> external_internal_index = {0, 1};
    if (externalInternalIndexVal != nullptr) {
        jclass pairClass = env->GetObjectClass(externalInternalIndexVal);
        jfieldID firstField = env->GetFieldID(pairClass, "first", "Ljava/lang/Object;");
        jfieldID secondField = env->GetFieldID(pairClass, "second", "Ljava/lang/Object;");
        jobject firstObj = env->GetObjectField(externalInternalIndexVal, firstField);
        jobject secondObj = env->GetObjectField(externalInternalIndexVal, secondField);
        
        jclass integerClass = env->FindClass("java/lang/Integer");
        jmethodID intValueMethod = env->GetMethodID(integerClass, "intValue", "()I");
        external_internal_index.first = env->CallIntMethod(firstObj, intValueMethod);
        external_internal_index.second = env->CallIntMethod(secondObj, intValueMethod);
    }

    jfieldID fieldMasterFingerprint = env->GetFieldID(clazz, "masterFingerprint", "Ljava/lang/String;");
    auto masterFingerprintVal = (jstring) env->GetObjectField(signer, fieldMasterFingerprint);
    const char *master_fingerprint = env->GetStringUTFChars(masterFingerprintVal, nullptr);

    jfieldID fieldSignerType = env->GetFieldID(clazz, "type", "Lcom/nunchuk/android/type/SignerType;");
    jobject fieldSignerTypeVal = (jobject) env->GetObjectField(signer, fieldSignerType);
    const SignerType &signer_type = convert2CSignerType(env, fieldSignerTypeVal);

    jfieldID fieldVisible = env->GetFieldID(clazz, "isVisible", "Z");
    auto isVisible = env->GetBooleanField(signer, fieldVisible);

    auto singleSigner = SingleSigner(name, xpub, public_key, derivation_path, external_internal_index, master_fingerprint, 0);
    singleSigner.set_type(signer_type);
    jfieldID fieldTagsId = env->GetFieldID(clazz, "tags", "Ljava/util/List;");
    auto tags = (jobject) env->GetObjectField(signer, fieldTagsId);
    singleSigner.set_tags(Serializer::convert2CSignerTags(env, tags));
    singleSigner.set_visible(isVisible);
    syslog(LOG_DEBUG, "[JNI][SingleSigner]name:: %s", singleSigner.get_name().c_str());
    syslog(LOG_DEBUG, "[JNI][SingleSigner]xpub:: %s", singleSigner.get_xpub().c_str());
    syslog(LOG_DEBUG, "[JNI][SingleSigner]path:: %s", singleSigner.get_derivation_path().c_str());
    syslog(LOG_DEBUG, "[JNI][SingleSigner]fingerPrint:: %s", singleSigner.get_master_fingerprint().c_str());
    syslog(LOG_DEBUG, "[JNI][SingleSigner]type:: %d", singleSigner.get_type());

    env->ReleaseStringUTFChars(nameVal, name);
    env->ReleaseStringUTFChars(xpubVal, xpub);
    env->ReleaseStringUTFChars(publicKeyVal, public_key);
    env->ReleaseStringUTFChars(derivationPathVal, derivation_path);
    env->ReleaseStringUTFChars(masterFingerprintVal, master_fingerprint);
    return singleSigner;
}

MasterSigner Serializer::convert2CMasterSigner(JNIEnv *env, jobject signer) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/MasterSigner");

    jfieldID fieldId = env->GetFieldID(clazz, "id", "Ljava/lang/String;");
    auto idVal = (jstring) env->GetObjectField(signer, fieldId);
    const char *id = env->GetStringUTFChars(idVal, JNI_FALSE);

    jfieldID fieldName = env->GetFieldID(clazz, "name", "Ljava/lang/String;");
    auto nameVal = (jstring) env->GetObjectField(signer, fieldName);
    const char *name = env->GetStringUTFChars(nameVal, JNI_FALSE);

    jfieldID fieldLastHealthCheck = env->GetFieldID(clazz, "lastHealthCheck", "J");
    auto last_health_check = env->GetLongField(signer, fieldLastHealthCheck);

    jfieldID fieldSoftware = env->GetFieldID(clazz, "software", "Z");
    auto software = env->GetBooleanField(signer, fieldSoftware);

    jfieldID fieldDevice = env->GetFieldID(clazz, "device", "Lcom/nunchuk/android/model/Device;");
    auto deviceVal = (jobject) env->GetObjectField(signer, fieldDevice);
    auto device = convert2CDevice(env, deviceVal);

    jfieldID fieldSignerType = env->GetFieldID(clazz, "type", "Lcom/nunchuk/android/type/SignerType;");
    jobject fieldSignerTypeVal = (jobject) env->GetObjectField(signer, fieldSignerType);
    SignerType signerType;
    if (software) {
        signerType = SignerType::SOFTWARE;
    } else {
        signerType = convert2CSignerType(env, fieldSignerTypeVal);
    }

    MasterSigner masterSigner = MasterSigner(id, device, last_health_check, signerType);
    masterSigner.set_name(name);
    jfieldID fieldTagsId = env->GetFieldID(clazz, "tags", "Ljava/util/List;");
    auto tags = (jobject) env->GetObjectField(signer, fieldTagsId);
    masterSigner.set_tags(Serializer::convert2CSignerTags(env, tags));
    jfieldID fieldVisible = env->GetFieldID(clazz, "isVisible", "Z");
    auto isVisible = env->GetBooleanField(signer, fieldVisible);
    masterSigner.set_visible(isVisible);
    jfieldID fieldNeedBackup = env->GetFieldID(clazz, "isNeedBackup", "Z");
    auto isNeedBackup = env->GetBooleanField(signer, fieldNeedBackup);
    masterSigner.set_need_backup(isNeedBackup);
    syslog(LOG_DEBUG, "[JNI][MasterSigner]id:: %s", masterSigner.get_id().c_str());
    syslog(LOG_DEBUG, "[JNI][MasterSigner]name:: %s", masterSigner.get_name().c_str());
    syslog(LOG_DEBUG, "[JNI][MasterSigner]path:: %s", masterSigner.get_device().get_path().c_str());
    syslog(LOG_DEBUG, "[JNI][MasterSigner]fingerPrint:: %s", masterSigner.get_device().get_master_fingerprint().c_str());

    env->ReleaseStringUTFChars(idVal, id);
    env->ReleaseStringUTFChars(nameVal, name);
    return masterSigner;
}

Device Serializer::convert2CDevice(JNIEnv *env, jobject device) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/Device");

    jfieldID fieldType = env->GetFieldID(clazz, "type", "Ljava/lang/String;");
    auto typeVal = (jstring) env->GetObjectField(device, fieldType);
    const char *type = env->GetStringUTFChars(typeVal, JNI_FALSE);

    jfieldID fieldModel = env->GetFieldID(clazz, "model", "Ljava/lang/String;");
    auto modelVal = (jstring) env->GetObjectField(device, fieldModel);
    const char *model = env->GetStringUTFChars(modelVal, JNI_FALSE);

    jfieldID fieldPath = env->GetFieldID(clazz, "path", "Ljava/lang/String;");
    auto pathVal = (jstring) env->GetObjectField(device, fieldPath);
    const char *path = env->GetStringUTFChars(pathVal, JNI_FALSE);

    jfieldID fieldMasterFingerprint = env->GetFieldID(clazz, "masterFingerprint", "Ljava/lang/String;");
    auto masterFingerprintVal = (jstring) env->GetObjectField(device, fieldMasterFingerprint);
    const char *master_fingerprint = env->GetStringUTFChars(masterFingerprintVal, JNI_FALSE);

    jfieldID fieldConnected = env->GetFieldID(clazz, "connected", "Z");
    auto connected = env->GetBooleanField(device, fieldConnected);

    jfieldID fieldNeedPassPhraseSent = env->GetFieldID(clazz, "needPassPhraseSent", "Z");
    auto needs_pass_phrase_sent = env->GetBooleanField(device, fieldNeedPassPhraseSent);

    jfieldID fieldNeedPinSet = env->GetFieldID(clazz, "needPinSet", "Z");
    auto need_pin_set = env->GetBooleanField(device, fieldNeedPinSet);

    const Device &device_ = Device(type, path, model, master_fingerprint, connected, needs_pass_phrase_sent, need_pin_set);
    syslog(LOG_DEBUG, "[JNI][Device]type:: %s", device_.get_type().c_str());
    syslog(LOG_DEBUG, "[JNI][Device]model:: %s", device_.get_model().c_str());
    syslog(LOG_DEBUG, "[JNI][Device]path:: %s", device_.get_path().c_str());
    syslog(LOG_DEBUG, "[JNI][Device]fingerPrint:: %s", device_.get_master_fingerprint().c_str());

    env->ReleaseStringUTFChars(typeVal, type);
    env->ReleaseStringUTFChars(modelVal, model);
    env->ReleaseStringUTFChars(pathVal, path);
    env->ReleaseStringUTFChars(masterFingerprintVal, master_fingerprint);
    return device_;
}

std::vector<SingleSigner> Serializer::convert2CSigners(JNIEnv *env, jobject signers) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(signers, sizeMethod);
    std::vector<SingleSigner> result;
    for (jint i = 0; i < size; i++) {
        auto item = (jobject) env->CallObjectMethod(signers, getMethod, i);
        const SingleSigner singleSigner = Serializer::convert2CSigner(env, item);
        result.push_back(singleSigner);
    }
    return result;
}

Wallet Serializer::convert2CWallet(JNIEnv *env, jobject wallet) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/bridge/WalletBridge");

    jfieldID fieldId = env->GetFieldID(clazz, "id", "Ljava/lang/String;");
    auto idVal = (jstring) env->GetObjectField(wallet, fieldId);
    const char *id = env->GetStringUTFChars(idVal, nullptr);

    jfieldID fieldName = env->GetFieldID(clazz, "name", "Ljava/lang/String;");
    auto nameVal = (jstring) env->GetObjectField(wallet, fieldName);
    const char *name = env->GetStringUTFChars(nameVal, nullptr);

    jfieldID fieldTotalRequireSigns = env->GetFieldID(clazz, "totalRequireSigns", "I");
    auto total_required_signs = (jint) env->GetIntField(wallet, fieldTotalRequireSigns);

    jfieldID fieldSigners = env->GetFieldID(clazz, "signers", "Ljava/util/List;");
    auto signersVal = (jobject) env->GetObjectField(wallet, fieldSigners);
    auto signers = Serializer::convert2CSigners(env, signersVal);

    jfieldID fieldAddressType = env->GetFieldID(clazz, "addressType", "I");
    jint addressTypeVal = env->GetIntField(wallet, fieldAddressType);
    auto address_type = Serializer::convert2CAddressType(addressTypeVal);

    jfieldID fieldEscrow = env->GetFieldID(clazz, "escrow", "Z");
    auto escrow = env->GetBooleanField(wallet, fieldEscrow);

    jfieldID fieldGapLimit = env->GetFieldID(clazz, "gapLimit", "I");
    auto gap_limit = (jint) env->GetIntField(wallet, fieldGapLimit);

    jfieldID fieldNeedBackup = env->GetFieldID(clazz, "needBackup", "Z");
    auto need_backup = env->GetBooleanField(wallet, fieldNeedBackup);

    jfieldID fieldArchived = env->GetFieldID(clazz, "archived", "Z");
    auto archived = env->GetBooleanField(wallet, fieldArchived);

    jfieldID fieldCreateDate = env->GetFieldID(clazz, "createDate", "J");
    auto create_date = env->GetLongField(wallet, fieldCreateDate);

    jfieldID fieldMiniscript = env->GetFieldID(clazz, "miniscript", "Ljava/lang/String;");
    auto miniscriptVal = (jstring) env->GetObjectField(wallet, fieldMiniscript);
    const char *miniscript = env->GetStringUTFChars(miniscriptVal, nullptr);

    Wallet updateWallet = (miniscript && strlen(miniscript) > 0) 
        ? Wallet(miniscript, signers, address_type, total_required_signs)  // Use miniscript constructor with keypath_m=0
        : Wallet(id, total_required_signs, signers.size(), signers, address_type, escrow, create_date);
    
    updateWallet.set_name(name);
    updateWallet.set_gap_limit(gap_limit);
    updateWallet.set_need_backup(need_backup);
    updateWallet.set_archived(archived);
    
    // Only set miniscript if not using miniscript constructor
    if (!(miniscript && strlen(miniscript) > 0)) {
        updateWallet.set_miniscript(miniscript);
    }

    env->ReleaseStringUTFChars(nameVal, name);
    env->ReleaseStringUTFChars(idVal, id);
    env->ReleaseStringUTFChars(miniscriptVal, miniscript);

    return updateWallet;
}

TxInput Serializer::convert2CTxInput(JNIEnv *env, jobject input) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/TxInput");

    jfieldID fieldFirst = env->GetFieldID(clazz, "first", "Ljava/lang/String;");
    auto firstVal = (jstring) env->GetObjectField(input, fieldFirst);
    auto firstStr = StringWrapper(env, firstVal);

    jfieldID fieldSecond = env->GetFieldID(clazz, "second", "I");
    auto secondVal = env->GetIntField(input, fieldSecond);

    return TxInput(firstStr, secondVal);
}

std::vector<TxInput> Serializer::convert2CTxInputs(JNIEnv *env, jobject inputs) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(inputs, sizeMethod);
    std::vector<TxInput> result;
    for (jint i = 0; i < size; i++) {
        auto _item = (jobject) env->CallObjectMethod(inputs, getMethod, i);
        auto item = Serializer::convert2CTxInput(env, _item);
        result.push_back(item);
    }
    return result;
}

TxOutput Serializer::convert2CTxOutput(JNIEnv *env, jobject input) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/TxOutput");

    jfieldID fieldFirst = env->GetFieldID(clazz, "first", "Ljava/lang/String;");
    auto firstVal = (jstring) env->GetObjectField(input, fieldFirst);
    auto first = StringWrapper(env, firstVal);

    jfieldID fieldSecond = env->GetFieldID(clazz, "second", "Lcom/nunchuk/android/model/Amount;");
    auto secondVal = env->GetObjectField(input, fieldSecond);

    TxOutput out(first, Serializer::convert2CAmount(env, secondVal));

    jfieldID fieldAssetId = env->GetFieldID(clazz, "assetId", "Ljava/lang/String;");
    if (fieldAssetId != nullptr) {
        auto assetVal = (jstring) env->GetObjectField(input, fieldAssetId);
        if (assetVal != nullptr) {
            auto hex = std::string(StringWrapper(env, assetVal));
            if (!hex.empty() && hex.size() % 2 == 0) {
                AssetId asset;
                asset.reserve(hex.size() / 2);
                for (size_t i = 0; i < hex.size(); i += 2) {
                    auto hi = hex[i];
                    auto lo = hex[i + 1];
                    auto decode = [](char c) -> int {
                        if (c >= '0' && c <= '9') return c - '0';
                        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                        return -1;
                    };
                    int h = decode(hi), l = decode(lo);
                    if (h < 0 || l < 0) {
                        asset.clear();
                        break;
                    }
                    asset.push_back(static_cast<unsigned char>((h << 4) | l));
                }
                out.assetId = std::move(asset);
            }
        }
    }

    return out;
}

std::vector<TxOutput> Serializer::convert2CTxOutputs(JNIEnv *env, jobject outputs) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(outputs, sizeMethod);
    std::vector<TxOutput> result;
    for (jint i = 0; i < size; i++) {
        auto _item = (jobject) env->CallObjectMethod(outputs, getMethod, i);
        auto item = Serializer::convert2CTxOutput(env, _item);
        result.push_back(item);
    }
    return result;
}

UnspentOutput Serializer::convert2CUnspentOutput(JNIEnv *env, jobject unspentOutput) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/UnspentOutput");

    jfieldID fieldTxId = env->GetFieldID(clazz, "txid", "Ljava/lang/String;");
    auto txIdVal = (jstring) env->GetObjectField(unspentOutput, fieldTxId);
    auto txId = StringWrapper(env, txIdVal);

    jfieldID fieldAddress = env->GetFieldID(clazz, "address", "Ljava/lang/String;");
    auto addressVal = (jstring) env->GetObjectField(unspentOutput, fieldAddress);
    auto address = StringWrapper(env, addressVal);

    jfieldID fieldVOut = env->GetFieldID(clazz, "vout", "I");
    auto vout = env->GetIntField(unspentOutput, fieldVOut);

    jfieldID fieldAmount = env->GetFieldID(clazz, "amount", "Lcom/nunchuk/android/model/Amount;");
    auto amountVal = env->GetObjectField(unspentOutput, fieldAmount);

    jfieldID fieldHeight = env->GetFieldID(clazz, "height", "I");
    auto height = env->GetIntField(unspentOutput, fieldHeight);

    jfieldID fieldMemo = env->GetFieldID(clazz, "memo", "Ljava/lang/String;");
    auto memoVal = (jstring) env->GetObjectField(unspentOutput, fieldMemo);
    auto memo = StringWrapper(env, memoVal);

    UnspentOutput output = UnspentOutput();
    output.set_txid(txId);
    output.set_vout(vout);
    output.set_address(address);
    output.set_amount(Serializer::convert2CAmount(env, amountVal));
    output.set_height(height);
    output.set_memo(memo);
    return output;
}

std::vector<UnspentOutput> Serializer::convert2CUnspentOutputs(JNIEnv *env, jobject unspentOutputs) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(unspentOutputs, sizeMethod);
    std::vector<UnspentOutput> result;
    for (jint i = 0; i < size; i++) {
        auto _item = (jobject) env->CallObjectMethod(unspentOutputs, getMethod, i);
        auto item = Serializer::convert2CUnspentOutput(env, _item);
        result.push_back(item);
    }
    return result;
}

std::map<std::string, Amount> Serializer::convert2CAmountsMap(JNIEnv *env, jobject outputs) {
    std::map<std::string, Amount> mapOut = std::map<std::string, Amount>();

    // Get the Map's entry Set.
    jclass mapClass = env->FindClass("java/util/Map");
    jmethodID entrySet = env->GetMethodID(mapClass, "entrySet", "()Ljava/util/Set;");
    jobject set = env->CallObjectMethod(outputs, entrySet);
    jclass setClass = env->FindClass("java/util/Set");
    jmethodID iteratorMethodId = env->GetMethodID(setClass, "iterator", "()Ljava/util/Iterator;");
    jobject iterator = env->CallObjectMethod(set, iteratorMethodId);

    // Get the Iterator method IDs
    jclass iteratorClass = env->FindClass("java/util/Iterator");
    jmethodID hasNext = env->GetMethodID(iteratorClass, "hasNext", "()Z");
    jmethodID next = env->GetMethodID(iteratorClass, "next", "()Ljava/lang/Object;");

    // Get the Entry class method IDs
    jclass entryClass = env->FindClass("java/util/Map$Entry");
    jmethodID getKey = env->GetMethodID(entryClass, "getKey", "()Ljava/lang/Object;");
    jmethodID getValue = env->GetMethodID(entryClass, "getValue", "()Ljava/lang/Object;");

    // Iterate over the entry Set
    while (env->CallBooleanMethod(iterator, hasNext)) {
        jobject entry = env->CallObjectMethod(iterator, next);
        auto key = (jstring) env->CallObjectMethod(entry, getKey);
        auto value = (jobject) env->CallObjectMethod(entry, getValue);
        auto keyStr = StringWrapper(env, key);
        Amount valueStr = Serializer::convert2CAmount(env, value);

        mapOut.insert(std::make_pair(keyStr, valueStr));
    }
    return mapOut;
}

Amount Serializer::convert2CAmount(JNIEnv *env, jobject amount) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/Amount");
    jfieldID fieldId = env->GetFieldID(clazz, "value", "J");
    return env->GetLongField(amount, fieldId);
}

NunchukMatrixEvent Serializer::convert2CMatrixEvent(JNIEnv *env, jobject event) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/NunchukMatrixEvent");

    jfieldID fieldType = env->GetFieldID(clazz, "type", "Ljava/lang/String;");
    auto typeVal = (jstring) env->GetObjectField(event, fieldType);
    auto type = env->GetStringUTFChars(typeVal, JNI_FALSE);

    jfieldID fieldContent = env->GetFieldID(clazz, "content", "Ljava/lang/String;");
    auto contentVal = (jstring) env->GetObjectField(event, fieldContent);
    auto content = env->GetStringUTFChars(contentVal, JNI_FALSE);

    jfieldID fieldEventId = env->GetFieldID(clazz, "eventId", "Ljava/lang/String;");
    auto eventIdVal = (jstring) env->GetObjectField(event, fieldEventId);
    auto eventId = env->GetStringUTFChars(eventIdVal, JNI_FALSE);

    jfieldID fieldRoomId = env->GetFieldID(clazz, "roomId", "Ljava/lang/String;");
    auto roomIdVal = (jstring) env->GetObjectField(event, fieldRoomId);
    auto roomId = env->GetStringUTFChars(roomIdVal, JNI_FALSE);

    jfieldID fieldSender = env->GetFieldID(clazz, "sender", "Ljava/lang/String;");
    auto senderVal = (jstring) env->GetObjectField(event, fieldSender);
    auto sender = env->GetStringUTFChars(senderVal, JNI_FALSE);

    jfieldID fieldTime = env->GetFieldID(clazz, "time", "J");
    auto time = env->GetLongField(event, fieldTime);

    NunchukMatrixEvent matrixEvent = NunchukMatrixEvent();
    matrixEvent.set_type(type);
    matrixEvent.set_content(content);
    matrixEvent.set_event_id(eventId);
    matrixEvent.set_room_id(roomId);
    matrixEvent.set_sender(sender);
    matrixEvent.set_ts(time);

    syslog(LOG_DEBUG, "[JNI][NunchukMatrixEvent]type:: %s", matrixEvent.get_type().c_str());
    syslog(LOG_DEBUG, "[JNI][NunchukMatrixEvent]content:: %s", matrixEvent.get_content().c_str());
    syslog(LOG_DEBUG, "[JNI][NunchukMatrixEvent]eventId:: %s", matrixEvent.get_event_id().c_str());
    syslog(LOG_DEBUG, "[JNI][NunchukMatrixEvent]roomId:: %s", matrixEvent.get_room_id().c_str());
    syslog(LOG_DEBUG, "[JNI][NunchukMatrixEvent]sender:: %s", matrixEvent.get_sender().c_str());
    syslog(LOG_DEBUG, "[JNI][NunchukMatrixEvent]time:: %ld", matrixEvent.get_ts());

    env->ReleaseStringUTFChars(typeVal, type);
    env->ReleaseStringUTFChars(contentVal, content);
    env->ReleaseStringUTFChars(eventIdVal, eventId);
    env->ReleaseStringUTFChars(roomIdVal, roomId);
    env->ReleaseStringUTFChars(senderVal, sender);

    return matrixEvent;
}

SatscardSlot::Status Serializer::convert2CSatsCardSlotStatus(JNIEnv *env, jobject satsCardSlotStatus) {
    jclass clazz = env->FindClass("com/nunchuk/android/type/SatsCardSlotStatus");
    jmethodID method = env->GetMethodID(clazz, "ordinal", "()I");
    jint ordinal = env->CallIntMethod(satsCardSlotStatus, method);
    syslog(LOG_DEBUG, "[JNI][Serializer::convert2CSatsCardSlotStatus]ordinal:: %d", ordinal);
    switch (ordinal) {
        case 0:
            return SatscardSlot::Status::UNUSED;
        case 1:
            return SatscardSlot::Status::SEALED;
        default:
            return SatscardSlot::Status::UNSEALED;
    }
}

SatscardSlot Serializer::convert2CSatsCardSlot(JNIEnv *env, jobject slot) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/SatsCardSlot");

    jfieldID fieldStatus = env->GetFieldID(clazz, "status", "Lcom/nunchuk/android/type/SatsCardSlotStatus;");
    auto statusVal = (jobject) env->GetObjectField(slot, fieldStatus);
    auto status = convert2CSatsCardSlotStatus(env, statusVal);

    jfieldID fieldAddress = env->GetFieldID(clazz, "address", "Ljava/lang/String;");
    auto addressVal = (jstring) env->GetObjectField(slot, fieldAddress);
    auto address = StringWrapper(env, addressVal);

    jfieldID fieldIndex = env->GetFieldID(clazz, "index", "I");
    auto index = env->GetIntField(slot, fieldIndex);

    jfieldID fieldBalance = env->GetFieldID(clazz, "balance", "Lcom/nunchuk/android/model/Amount;");
    auto balanceVal = (jobject) env->GetObjectField(slot, fieldBalance);
    auto balance = convert2CAmount(env, balanceVal);

    jfieldID fieldConfirmed = env->GetFieldID(clazz, "isConfirmed", "Z");
    auto isConfirmed = env->GetBooleanField(slot, fieldConfirmed);

    jfieldID fieldOutputs = env->GetFieldID(clazz, "outputs", "Ljava/util/List;");
    auto outputsVal = (jobject) env->GetObjectField(slot, fieldOutputs);
    auto outputs = Serializer::convert2CUnspentOutputs(env, outputsVal);

    auto publicKeyFieldID = env->GetFieldID(clazz, "publicKey", "[B");
    auto publicKeyByteArray = (jbyteArray) env->GetObjectField(slot, publicKeyFieldID);
    auto publicKeyVal = convert2CByteArray(env, publicKeyByteArray);

    auto privateKeyFieldID = env->GetFieldID(clazz, "privateKey", "[B");
    auto privateKeyByteArray = (jbyteArray) env->GetObjectField(slot, privateKeyFieldID);
    auto firstBytePrivateKey = env->GetByteArrayElements(privateKeyByteArray, JNI_FALSE);
    std::vector<unsigned char> privateKeyVal((char *) firstBytePrivateKey,
                                             (char *) firstBytePrivateKey + env->GetArrayLength(privateKeyByteArray));
    env->ReleaseByteArrayElements(privateKeyByteArray, firstBytePrivateKey, JNI_ABORT);

    auto chainCodeFieldID = env->GetFieldID(clazz, "chainCode", "[B");
    auto chainCodeArray = (jbyteArray) env->GetObjectField(slot, chainCodeFieldID);
    auto firstByteChainCode = env->GetByteArrayElements(chainCodeArray, JNI_FALSE);
    std::vector<unsigned char> chainCodeVal((char *) firstByteChainCode,
                                            (char *) firstByteChainCode + env->GetArrayLength(chainCodeArray));
    env->ReleaseByteArrayElements(chainCodeArray, firstByteChainCode, JNI_ABORT);

    auto masterPrivateKeyFieldID = env->GetFieldID(clazz, "masterPrivateKey", "[B");
    auto masterPrivateKeyArray = (jbyteArray) env->GetObjectField(slot, masterPrivateKeyFieldID);
    auto firstByteMasterPrivateKey = env->GetByteArrayElements(masterPrivateKeyArray, JNI_FALSE);
    std::vector<unsigned char> masterPrivateKeyVal((char *) firstByteMasterPrivateKey,
                                                   (char *) firstByteMasterPrivateKey + env->GetArrayLength(masterPrivateKeyArray));
    env->ReleaseByteArrayElements(masterPrivateKeyArray, firstByteMasterPrivateKey, JNI_ABORT);

    auto satsCardSlot = SatscardSlot();
    satsCardSlot.set_status(status);
    satsCardSlot.set_address(address);
    satsCardSlot.set_index(index);
    satsCardSlot.set_balance(balance);
    satsCardSlot.set_confirmed(isConfirmed);
    satsCardSlot.set_utxos(outputs);
    satsCardSlot.set_pubkey(publicKeyVal);
    satsCardSlot.set_privkey(privateKeyVal);
    satsCardSlot.set_chain_code(chainCodeVal);
    satsCardSlot.set_master_privkey(masterPrivateKeyVal);

    return satsCardSlot;
}

std::vector<SatscardSlot> Serializer::convert2CSatsCardSlots(JNIEnv *env, jobject slots) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(slots, sizeMethod);
    std::vector<SatscardSlot> result;
    for (jint i = 0; i < size; i++) {
        auto _item = (jobject) env->CallObjectMethod(slots, getMethod, i);
        auto item = Serializer::convert2CSatsCardSlot(env, _item);
        result.push_back(item);
    }
    return result;
}

std::vector<unsigned char> Serializer::convert2CByteArray(JNIEnv *env, jbyteArray byteArray) {
    auto element = env->GetByteArrayElements(byteArray, nullptr);
    std::vector<unsigned char> ret(element, element + env->GetArrayLength(byteArray));
    env->ReleaseByteArrayElements(byteArray, element, JNI_ABORT);
    return ret;
}

std::vector<NDEFRecord> Serializer::convert2CRecords(JNIEnv *env, jobjectArray records) {
    static auto NdefRecordClass = (jclass) env->NewGlobalRef(
            env->FindClass("android/nfc/NdefRecord"));
    static jmethodID getIdMethod = env->GetMethodID(NdefRecordClass, "getId", "()[B");
    static jmethodID getPayloadMethod = env->GetMethodID(NdefRecordClass, "getPayload", "()[B");
    static jmethodID getTnfMethod = env->GetMethodID(NdefRecordClass, "getTnf", "()S");
    static jmethodID getTypeMethod = env->GetMethodID(NdefRecordClass, "getType", "()[B");
    
    int length = env->GetArrayLength(records);
    std::vector<NDEFRecord> ret;
    ret.reserve(length);

    for (int i = 0; i < length; ++i) {
        auto record = env->GetObjectArrayElement(records, i);
        auto id = (jbyteArray) env->CallObjectMethod(record, getIdMethod);
        auto payload = (jbyteArray) env->CallObjectMethod(record, getPayloadMethod);
        auto tnf = env->CallShortMethod(record, getTnfMethod);
        auto type = (jbyteArray) env->CallObjectMethod(record, getTypeMethod);
        
        ret.push_back(NDEFRecord{
                static_cast<unsigned char>(tnf),
                convert2CByteArray(env, type),
                convert2CByteArray(env, id),
                convert2CByteArray(env, payload),
        });
        
        env->DeleteLocalRef(record);
        env->DeleteLocalRef(id);
        env->DeleteLocalRef(payload);
        env->DeleteLocalRef(type);
    }
    return ret;
}

CoinTag Serializer::convert2CCoinTag(JNIEnv *env, jobject tag) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/CoinTag");

    jfieldID fieldId = env->GetFieldID(clazz, "id", "I");
    auto id = env->GetIntField(tag, fieldId);

    jfieldID fieldName = env->GetFieldID(clazz, "name", "Ljava/lang/String;");
    auto nameVal = (jstring) env->GetObjectField(tag, fieldName);
    auto name = StringWrapper(env, nameVal);

    jfieldID fieldColor = env->GetFieldID(clazz, "color", "Ljava/lang/String;");
    auto colorVal = (jstring) env->GetObjectField(tag, fieldColor);
    auto color = StringWrapper(env, colorVal);

    return CoinTag(id, name, color);
}

CoinCollection Serializer::convert2CCoinCollection(JNIEnv *env, jobject collection) {
    jclass clazz = env->FindClass("com/nunchuk/android/model/CoinCollection");

    jfieldID fieldId = env->GetFieldID(clazz, "id", "I");
    auto id = env->GetIntField(collection, fieldId);

    jfieldID fieldName = env->GetFieldID(clazz, "name", "Ljava/lang/String;");
    auto nameVal = (jstring) env->GetObjectField(collection, fieldName);
    auto name = StringWrapper(env, nameVal);
    jfieldID fieldAddNewCoin = env->GetFieldID(clazz, "isAddNewCoin", "Z");
    auto isAddNewCoin = env->GetBooleanField(collection, fieldAddNewCoin);
    jfieldID fieldAutoLock = env->GetFieldID(clazz, "isAutoLock", "Z");
    auto isAutoLock = env->GetBooleanField(collection, fieldAutoLock);
    jfieldID fieldTagsId = env->GetFieldID(clazz, "tagIds", "Ljava/util/Set;");
    auto tags = (jobject) env->GetObjectField(collection, fieldTagsId);

    CoinCollection coinCollection = CoinCollection(id, name);
    coinCollection.set_add_new_coin(isAddNewCoin);
    coinCollection.set_auto_lock(isAutoLock);
    coinCollection.set_add_coins_with_tag(Serializer::convert2CSetInt(env, tags));
    return coinCollection;
}

std::vector<CoinTag> Serializer::convert2CCoinTags(JNIEnv *env, jobject tags) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(tags, sizeMethod);
    std::vector<CoinTag> result;
    for (jint i = 0; i < size; i++) {
        auto item = (jobject) env->CallObjectMethod(tags, getMethod, i);
        auto tag = Serializer::convert2CCoinTag(env, item);
        result.push_back(tag);
    }
    return result;
}

std::vector<CoinCollection> Serializer::convert2CCoinCollections(JNIEnv *env, jobject collections) {
    jclass cList = env->FindClass("java/util/List");

    jmethodID sizeMethod = env->GetMethodID(cList, "size", "()I");
    jmethodID getMethod = env->GetMethodID(cList, "get", "(I)Ljava/lang/Object;");

    jint size = env->CallIntMethod(collections, sizeMethod);
    std::vector<CoinCollection> result;
    for (jint i = 0; i < size; i++) {
        auto item = (jobject) env->CallObjectMethod(collections, getMethod, i);
        auto collection = Serializer::convert2CCoinCollection(env, item);
        result.push_back(collection);
    }
    return result;
}

SigningPath Serializer::convert2CSigningPath(JNIEnv *env, jobject signingPathObj) {
    SigningPath result;
    if (signingPathObj == nullptr) {
        return result;
    }
    jclass signingPathClass = env->GetObjectClass(signingPathObj);
    jfieldID pathField = env->GetFieldID(signingPathClass, "path", "Ljava/util/List;");
    jobject pathList = env->GetObjectField(signingPathObj, pathField);
    if (pathList == nullptr) {
        return result;
    }
    jclass listClass = env->FindClass("java/util/List");
    jmethodID sizeMethod = env->GetMethodID(listClass, "size", "()I");
    jmethodID getMethod = env->GetMethodID(listClass, "get", "(I)Ljava/lang/Object;");
    jclass integerClass = env->FindClass("java/lang/Integer");
    jmethodID intValueMethod = env->GetMethodID(integerClass, "intValue", "()I");
    
    jint outerSize = env->CallIntMethod(pathList, sizeMethod);
    for (jint i = 0; i < outerSize; ++i) {
        jobject innerList = env->CallObjectMethod(pathList, getMethod, i);
        jint innerSize = env->CallIntMethod(innerList, sizeMethod);
        std::vector<size_t> innerVec;
        for (jint j = 0; j < innerSize; ++j) {
            jobject intObj = env->CallObjectMethod(innerList, getMethod, j);
            jint value = env->CallIntMethod(intObj, intValueMethod);
            innerVec.push_back(static_cast<size_t>(value));
            env->DeleteLocalRef(intObj);
        }
        result.push_back(innerVec);
        env->DeleteLocalRef(innerList);
    }
    return result;
}

GroupSpendingLimit Serializer::convert2CGroupSpendingLimit(JNIEnv *env, jobject obj) {
    GroupSpendingLimit result;
    if (obj == nullptr) return result;
    jclass clazz = env->GetObjectClass(obj);

    jfieldID fieldInterval = env->GetFieldID(clazz, "interval",
                                             "Lcom/nunchuk/android/type/GroupSpendingLimitInterval;");
    jobject intervalObj = env->GetObjectField(obj, fieldInterval);
    if (intervalObj != nullptr) {
        jclass enumClazz = env->GetObjectClass(intervalObj);
        jmethodID ordinalMethod = env->GetMethodID(enumClazz, "ordinal", "()I");
        jint ordinal = env->CallIntMethod(intervalObj, ordinalMethod);
        result.set_interval(static_cast<GroupSpendingLimitInterval>(ordinal));
        env->DeleteLocalRef(enumClazz);
        env->DeleteLocalRef(intervalObj);
    }

    jfieldID fieldAmount = env->GetFieldID(clazz, "amount", "Ljava/lang/String;");
    auto amountVal = (jstring) env->GetObjectField(obj, fieldAmount);
    if (amountVal != nullptr) {
        const char *amount = env->GetStringUTFChars(amountVal, nullptr);
        result.set_amount(amount);
        env->ReleaseStringUTFChars(amountVal, amount);
        env->DeleteLocalRef(amountVal);
    }

    jfieldID fieldCurrency = env->GetFieldID(clazz, "currency", "Ljava/lang/String;");
    auto currencyVal = (jstring) env->GetObjectField(obj, fieldCurrency);
    if (currencyVal != nullptr) {
        const char *currency = env->GetStringUTFChars(currencyVal, nullptr);
        result.set_currency(currency);
        env->ReleaseStringUTFChars(currencyVal, currency);
        env->DeleteLocalRef(currencyVal);
    }

    env->DeleteLocalRef(clazz);
    return result;
}

GroupPlatformKeyPolicy Serializer::convert2CGroupPlatformKeyPolicy(JNIEnv *env, jobject obj) {
    GroupPlatformKeyPolicy result;
    if (obj == nullptr) return result;
    jclass clazz = env->GetObjectClass(obj);

    jfieldID fieldAutoBroadcast = env->GetFieldID(clazz, "autoBroadcastTransaction", "Z");
    result.set_auto_broadcast_transaction(env->GetBooleanField(obj, fieldAutoBroadcast));

    jfieldID fieldDelay = env->GetFieldID(clazz, "signingDelaySeconds", "I");
    result.set_signing_delay_seconds(env->GetIntField(obj, fieldDelay));

    jfieldID fieldLimit = env->GetFieldID(clazz, "spendingLimit",
                                          "Lcom/nunchuk/android/model/GroupSpendingLimit;");
    jobject limitObj = env->GetObjectField(obj, fieldLimit);
    if (limitObj != nullptr) {
        result.set_spending_limit(convert2CGroupSpendingLimit(env, limitObj));
        env->DeleteLocalRef(limitObj);
    }

    env->DeleteLocalRef(clazz);
    return result;
}

GroupPlatformKeySignerPolicy Serializer::convert2CGroupPlatformKeySignerPolicy(JNIEnv *env,
                                                                                jobject obj) {
    GroupPlatformKeySignerPolicy result;
    if (obj == nullptr) return result;
    jclass clazz = env->GetObjectClass(obj);

    jfieldID fieldFingerprint = env->GetFieldID(clazz, "masterFingerprint", "Ljava/lang/String;");
    auto fingerprintVal = (jstring) env->GetObjectField(obj, fieldFingerprint);
    if (fingerprintVal != nullptr) {
        const char *fingerprint = env->GetStringUTFChars(fingerprintVal, nullptr);
        result.set_master_fingerprint(fingerprint);
        env->ReleaseStringUTFChars(fingerprintVal, fingerprint);
        env->DeleteLocalRef(fingerprintVal);
    }

    jfieldID fieldPolicy = env->GetFieldID(clazz, "policy",
                                           "Lcom/nunchuk/android/model/GroupPlatformKeyPolicy;");
    jobject policyObj = env->GetObjectField(obj, fieldPolicy);
    if (policyObj != nullptr) {
        result.set_policy(convert2CGroupPlatformKeyPolicy(env, policyObj));
        env->DeleteLocalRef(policyObj);
    }

    env->DeleteLocalRef(clazz);
    return result;
}

GroupPlatformKeyPolicies Serializer::convert2CGroupPlatformKeyPolicies(JNIEnv *env, jobject obj) {
    GroupPlatformKeyPolicies result;
    if (obj == nullptr) return result;
    jclass clazz = env->GetObjectClass(obj);

    jfieldID fieldGlobal = env->GetFieldID(clazz, "global",
                                           "Lcom/nunchuk/android/model/GroupPlatformKeyPolicy;");
    jobject globalObj = env->GetObjectField(obj, fieldGlobal);
    if (globalObj != nullptr) {
        result.set_global(convert2CGroupPlatformKeyPolicy(env, globalObj));
        env->DeleteLocalRef(globalObj);
    }

    jfieldID fieldSigners = env->GetFieldID(clazz, "signers", "Ljava/util/List;");
    jobject signersList = env->GetObjectField(obj, fieldSigners);
    if (signersList != nullptr) {
        jclass listClass = env->FindClass("java/util/List");
        jmethodID sizeMethod = env->GetMethodID(listClass, "size", "()I");
        jmethodID getMethod = env->GetMethodID(listClass, "get", "(I)Ljava/lang/Object;");
        jint size = env->CallIntMethod(signersList, sizeMethod);
        std::vector<GroupPlatformKeySignerPolicy> signers;
        for (jint i = 0; i < size; i++) {
            jobject item = env->CallObjectMethod(signersList, getMethod, i);
            signers.push_back(convert2CGroupPlatformKeySignerPolicy(env, item));
            env->DeleteLocalRef(item);
        }
        result.set_signers(signers);
        env->DeleteLocalRef(listClass);
        env->DeleteLocalRef(signersList);
    }

    env->DeleteLocalRef(clazz);
    return result;
}

GroupDummyTransactionSignature Serializer::convert2CGroupDummyTransactionSignature(JNIEnv *env,
                                                                                    jobject obj) {
    GroupDummyTransactionSignature result;
    if (obj == nullptr) return result;
    jclass clazz = env->GetObjectClass(obj);

    jfieldID fieldFingerprint = env->GetFieldID(clazz, "masterFingerprint", "Ljava/lang/String;");
    auto fingerprintVal = (jstring) env->GetObjectField(obj, fieldFingerprint);
    if (fingerprintVal != nullptr) {
        const char *fingerprint = env->GetStringUTFChars(fingerprintVal, nullptr);
        result.set_master_fingerprint(fingerprint);
        env->ReleaseStringUTFChars(fingerprintVal, fingerprint);
        env->DeleteLocalRef(fingerprintVal);
    }

    jfieldID fieldSignature = env->GetFieldID(clazz, "signature", "Ljava/lang/String;");
    auto signatureVal = (jstring) env->GetObjectField(obj, fieldSignature);
    if (signatureVal != nullptr) {
        const char *signature = env->GetStringUTFChars(signatureVal, nullptr);
        result.set_signature(signature);
        env->ReleaseStringUTFChars(signatureVal, signature);
        env->DeleteLocalRef(signatureVal);
    }

    env->DeleteLocalRef(clazz);
    return result;
}

GroupDummyTransaction Serializer::convert2CGroupDummyTransaction(JNIEnv *env, jobject obj) {
    GroupDummyTransaction result;
    if (obj == nullptr) return result;
    jclass clazz = env->GetObjectClass(obj);

    // id
    jfieldID fieldId = env->GetFieldID(clazz, "id", "Ljava/lang/String;");
    auto idVal = (jstring) env->GetObjectField(obj, fieldId);
    if (idVal != nullptr) {
        const char *id = env->GetStringUTFChars(idVal, nullptr);
        result.set_id(id);
        env->ReleaseStringUTFChars(idVal, id);
        env->DeleteLocalRef(idVal);
    }

    // walletId
    jfieldID fieldWalletId = env->GetFieldID(clazz, "walletId", "Ljava/lang/String;");
    auto walletIdVal = (jstring) env->GetObjectField(obj, fieldWalletId);
    if (walletIdVal != nullptr) {
        const char *walletId = env->GetStringUTFChars(walletIdVal, nullptr);
        result.set_wallet_id(walletId);
        env->ReleaseStringUTFChars(walletIdVal, walletId);
        env->DeleteLocalRef(walletIdVal);
    }

    // type (enum ordinal)
    jfieldID fieldType = env->GetFieldID(clazz, "type",
                                         "Lcom/nunchuk/android/type/GroupDummyTransactionType;");
    jobject typeObj = env->GetObjectField(obj, fieldType);
    if (typeObj != nullptr) {
        jclass enumClazz = env->GetObjectClass(typeObj);
        jmethodID ordinalMethod = env->GetMethodID(enumClazz, "ordinal", "()I");
        jint ordinal = env->CallIntMethod(typeObj, ordinalMethod);
        result.set_type(static_cast<GroupDummyTransactionType>(ordinal));
        env->DeleteLocalRef(enumClazz);
        env->DeleteLocalRef(typeObj);
    }

    // status (enum ordinal)
    jfieldID fieldStatus = env->GetFieldID(clazz, "status",
                                           "Lcom/nunchuk/android/type/GroupDummyTransactionStatus;");
    jobject statusObj = env->GetObjectField(obj, fieldStatus);
    if (statusObj != nullptr) {
        jclass enumClazz = env->GetObjectClass(statusObj);
        jmethodID ordinalMethod = env->GetMethodID(enumClazz, "ordinal", "()I");
        jint ordinal = env->CallIntMethod(statusObj, ordinalMethod);
        result.set_status(static_cast<GroupDummyTransactionStatus>(ordinal));
        env->DeleteLocalRef(enumClazz);
        env->DeleteLocalRef(statusObj);
    }

    // requiredSignatures
    jfieldID fieldRequired = env->GetFieldID(clazz, "requiredSignatures", "I");
    result.set_required_signatures(env->GetIntField(obj, fieldRequired));

    // pendingSignatures
    jfieldID fieldPending = env->GetFieldID(clazz, "pendingSignatures", "I");
    result.set_pending_signatures(env->GetIntField(obj, fieldPending));

    // requestBody
    jfieldID fieldRequestBody = env->GetFieldID(clazz, "requestBody", "Ljava/lang/String;");
    auto requestBodyVal = (jstring) env->GetObjectField(obj, fieldRequestBody);
    if (requestBodyVal != nullptr) {
        const char *requestBody = env->GetStringUTFChars(requestBodyVal, nullptr);
        result.set_request_body(requestBody);
        env->ReleaseStringUTFChars(requestBodyVal, requestBody);
        env->DeleteLocalRef(requestBodyVal);
    }

    // signatures (List<GroupDummyTransactionSignature>)
    jfieldID fieldSignatures = env->GetFieldID(clazz, "signatures", "Ljava/util/List;");
    jobject sigList = env->GetObjectField(obj, fieldSignatures);
    if (sigList != nullptr) {
        jclass listClass = env->FindClass("java/util/List");
        jmethodID sizeMethod = env->GetMethodID(listClass, "size", "()I");
        jmethodID getMethod = env->GetMethodID(listClass, "get", "(I)Ljava/lang/Object;");
        jint size = env->CallIntMethod(sigList, sizeMethod);
        std::vector<GroupDummyTransactionSignature> signatures;
        for (jint i = 0; i < size; i++) {
            jobject item = env->CallObjectMethod(sigList, getMethod, i);
            signatures.push_back(convert2CGroupDummyTransactionSignature(env, item));
            env->DeleteLocalRef(item);
        }
        result.set_signatures(signatures);
        env->DeleteLocalRef(listClass);
        env->DeleteLocalRef(sigList);
    }

    // createdAt
    jfieldID fieldCreatedAt = env->GetFieldID(clazz, "createdAt", "J");
    result.set_created_at((time_t) env->GetLongField(obj, fieldCreatedAt));

    env->DeleteLocalRef(clazz);
    return result;
}
AssetId Serializer::convert2CAssetId(JNIEnv *env, jstring hex) {
    AssetId asset;
    if (hex == nullptr) return asset;
    auto hexStr = std::string(StringWrapper(env, hex));
    if (hexStr.empty() || (hexStr.size() % 2) != 0) return asset;
    auto decode = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    asset.reserve(hexStr.size() / 2);
    for (size_t i = 0; i < hexStr.size(); i += 2) {
        int h = decode(hexStr[i]);
        int l = decode(hexStr[i + 1]);
        if (h < 0 || l < 0) {
            asset.clear();
            return asset;
        }
        asset.push_back(static_cast<unsigned char>((h << 4) | l));
    }
    return asset;
}

std::map<AssetId, std::map<std::string, Amount>>
Serializer::convert2CLiquidOutputs(JNIEnv *env, jobject outputs) {
    std::map<AssetId, std::map<std::string, Amount>> result;

    jclass mapClass = env->FindClass("java/util/Map");
    jmethodID entrySet = env->GetMethodID(mapClass, "entrySet", "()Ljava/util/Set;");
    jobject set = env->CallObjectMethod(outputs, entrySet);
    jclass setClass = env->FindClass("java/util/Set");
    jmethodID iteratorMethodId = env->GetMethodID(setClass, "iterator", "()Ljava/util/Iterator;");
    jobject iterator = env->CallObjectMethod(set, iteratorMethodId);

    jclass iteratorClass = env->FindClass("java/util/Iterator");
    jmethodID hasNext = env->GetMethodID(iteratorClass, "hasNext", "()Z");
    jmethodID next = env->GetMethodID(iteratorClass, "next", "()Ljava/lang/Object;");

    jclass entryClass = env->FindClass("java/util/Map$Entry");
    jmethodID getKey = env->GetMethodID(entryClass, "getKey", "()Ljava/lang/Object;");
    jmethodID getValue = env->GetMethodID(entryClass, "getValue", "()Ljava/lang/Object;");

    while (env->CallBooleanMethod(iterator, hasNext)) {
        jobject entry = env->CallObjectMethod(iterator, next);
        auto keyHex = (jstring) env->CallObjectMethod(entry, getKey);
        auto innerMap = env->CallObjectMethod(entry, getValue);
        AssetId asset = convert2CAssetId(env, keyHex);
        result[asset] = convert2CAmountsMap(env, innerMap);
        env->DeleteLocalRef(entry);
    }
    return result;
}
