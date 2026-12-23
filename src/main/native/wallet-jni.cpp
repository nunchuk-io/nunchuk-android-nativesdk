#include <cstring>
#include <jni.h>
#include <nunchuk.h>
#include "nunchukprovider.h"
#include "serializer.h"
#include "deserializer.h"
#include "string-wrapper.h"

using namespace nunchuk;

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getWallets(JNIEnv *env, jobject thiz) {
    try {
        auto wallets = NunchukProvider::get()->nu->GetWallets();
        return Deserializer::convert2JWallets(env, wallets);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_draftWallet(
        JNIEnv *env,
        jobject thiz,
        jstring name,
        jint require_signs,
        jobject signers,
        jint address_type,
        jboolean is_escrow,
        jstring description
) {
    syslog(LOG_DEBUG, "[JNI] draftWallet()");
    syslog(LOG_DEBUG, "[JNI] require_signs::%d", require_signs);
    try {
        const std::vector<SingleSigner> &singleSigners = Serializer::convert2CSigners(env, signers);
        AddressType type = Serializer::convert2CAddressType(address_type);
        auto filePath = NunchukProvider::get()->nu->DraftWallet(
                StringWrapper(env, name),
                require_signs,
                singleSigners.size(),
                singleSigners,
                type,
                is_escrow,
                StringWrapper(env, description)
        );
        return env->NewStringUTF(filePath.c_str());
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] draftWallet error::%s", e.what());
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
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createWallet(
        JNIEnv *env,
        jobject thiz,
        jstring name,
        jint require_signs,
        jobject signers,
        jint address_type,
        jboolean is_escrow,
        jstring description,
        jstring decoy_pin,
        jboolean disableValueKeyset
) {
    syslog(LOG_DEBUG, "[JNI] createWallet()");
    syslog(LOG_DEBUG, "[JNI] require_signs::%d", require_signs);
    try {
        const std::vector<SingleSigner> &singleSigners = Serializer::convert2CSigners(env, signers);
        AddressType type = Serializer::convert2CAddressType(address_type);

        WalletTemplate wallet_template = disableValueKeyset
                                         ? WalletTemplate::DISABLE_KEY_PATH
                                         : WalletTemplate::DEFAULT;

        const Wallet &wallet = NunchukProvider::get()->nu->CreateWallet(
                StringWrapper(env, name),
                require_signs,
                singleSigners.size(),
                singleSigners,
                type,
                is_escrow,
                StringWrapper(env, description),
                false,
                StringWrapper(env, decoy_pin),
                wallet_template
        );
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] createWallet error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportWallet(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jstring file_path,
        jint format
) {
    try {
        return NunchukProvider::get()->nu->ExportWallet(
                StringWrapper(env, wallet_id),
                StringWrapper(env, file_path),
                Serializer::convert2CExportFormat(format)
        );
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportCoboWallet(JNIEnv *env, jobject thiz,
                                                                      jstring wallet_id) {
    try {
        auto values = NunchukProvider::get()->nu->ExportCoboWallet(
                StringWrapper(env, wallet_id)
        );
        return Deserializer::convert2JListString(env, values);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportKeystoneWallet(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jint density
) {
    try {
        auto values = NunchukProvider::get()->nu->ExportKeystoneWallet(
                StringWrapper(env, wallet_id),
                density
        );
        return Deserializer::convert2JListString(env, values);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_importKeystoneWallet(
        JNIEnv *env,
        jobject thiz,
        jobject qr_data,
        jstring description
) {
    auto cQrData = Serializer::convert2CListString(env, qr_data);
    try {
        auto wallet = NunchukProvider::get()->nu->ImportKeystoneWallet(
                cQrData,
                StringWrapper(env, description)
        );
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getWallet(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id
) {
    try {
        const auto &wallet = NunchukProvider::get()->nu->GetWallet(
                StringWrapper(env, wallet_id));
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_updateWallet(
        JNIEnv *env,
        jobject thiz,
        jobject wallet
) {
    try {
        auto updateWallet = Serializer::convert2CWallet(env, wallet);
        return NunchukProvider::get()->nu->UpdateWallet(updateWallet);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_deleteWallet(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id
) {
    try {
        return NunchukProvider::get()->nu->DeleteWallet(
                StringWrapper(env, wallet_id));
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_importWallet(
        JNIEnv *env,
        jobject thiz,
        jstring file_path,
        jstring name,
        jstring description
) {
    try {
        auto wallet = NunchukProvider::get()->nu->ImportWalletDescriptor(
                StringWrapper(env, file_path),
                StringWrapper(env, name),
                StringWrapper(env, description)
        );
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_parseWalletDescriptor(
        JNIEnv *env,
        jobject thiz,
        jstring content
) {
    try {
        auto wallet = NunchukProvider::get()->nuUtils->ParseWalletDescriptor(
                StringWrapper(env, content)
        );
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_hasSigner(
        JNIEnv *env,
        jobject thiz,
        jobject signer
) {
    try {
        return NunchukProvider::get()->nu->HasSigner(Serializer::convert2CSigner(env, signer));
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_setSelectedWallet(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id
) {
    try {
        return NunchukProvider::get()->nu->SetSelectedWallet(StringWrapper(env, wallet_id));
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
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportWalletToBsmsById(JNIEnv *env,
                                                                            jobject thiz,
                                                                            jstring wallet_id) {
    try {
        auto data = NunchukProvider::get()->nu->GetWalletExportData(StringWrapper(env, wallet_id),
                                                                    ExportFormat::BSMS);
        return env->NewStringUTF(data.c_str());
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportWalletToQRDescriptor(JNIEnv *env,
                                                                               jobject thiz,
                                                                               jstring wallet_id) {
    try {
        auto data = NunchukProvider::get()->nu->GetWalletExportData(StringWrapper(env, wallet_id),
                ExportFormat::DESCRIPTOR_EXTERNAL_ALL);
        return env->NewStringUTF(data.c_str());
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_hasWallet(JNIEnv *env, jobject thiz,
                                                               jstring wallet_id) {
    try {
        return NunchukProvider::get()->nu->HasWallet(StringWrapper(env, wallet_id));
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportWalletToBsms(JNIEnv *env, jobject thiz,
                                                                        jobject wallet) {
    try {
        auto data = NunchukProvider::get()->nu->GetWalletExportData(
                Serializer::convert2CWallet(env, wallet),
                ExportFormat::BSMS);
        return env->NewStringUTF(data.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}
extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_forceRefreshWallet(JNIEnv *env, jobject thiz,
                                                                        jstring wallet_id) {
    try {
        NunchukProvider::get()->nu->ForceRefreshWallet(StringWrapper(env, wallet_id));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportCoinControlData(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring wallet_id) {
    try {
        auto data = NunchukProvider::get()->nu->ExportCoinControlData(
                StringWrapper(env, wallet_id));
        return env->NewStringUTF(data.c_str());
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_importCoinControlData(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring wallet_id,
                                                                           jstring data,
                                                                           jboolean force) {
    try {
        return NunchukProvider::get()->nu->ImportCoinControlData(StringWrapper(env, wallet_id),
                                                                 StringWrapper(env, data), force);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportCoinControlBIP329(JNIEnv *env,
                                                                             jobject thiz,
                                                                             jstring wallet_id) {
    try {
        auto data = NunchukProvider::get()->nu->ExportBIP329(StringWrapper(env, wallet_id));
        return env->NewStringUTF(data.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return JNI_FALSE;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return JNI_FALSE;
    }
}
extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_importCoinControlBIP329(JNIEnv *env,
                                                                             jobject thiz,
                                                                             jstring wallet_id,
                                                                             jstring data) {
    try {
        NunchukProvider::get()->nu->ImportBIP329(StringWrapper(env, wallet_id),
                                                 StringWrapper(env, data));
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getCoinAncestry(JNIEnv *env, jobject thiz,
                                                                     jstring wallet_id,
                                                                     jstring tx_id, jint vout) {
    try {
        auto outputs = NunchukProvider::get()->nu->GetCoinAncestry(StringWrapper(env, wallet_id),
                                                                   StringWrapper(env, tx_id), vout);
        return Deserializer::convert2JCollectionUnspentOutputs(env, outputs);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getAddressByIndex(JNIEnv *env, jobject thiz,
                                                                       jobject wallet, jint from,
                                                                       jint to) {
    try {
        auto cWallet = Serializer::convert2CWallet(env, wallet);
        auto addresses = Utils::DeriveAddresses(cWallet, from, to);
        return Deserializer::convert2JListString(env, addresses);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_parseKeystoneWallet(JNIEnv *env, jobject thiz,
                                                                         jint chain,
                                                                         jobject qr_data) {
    auto cQrData = Serializer::convert2CListString(env, qr_data);
    auto cChain = Serializer::convert2CChain(chain);
    try {
        auto wallet = Utils::ParseKeystoneWallet(cChain, cQrData);
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        try {
            if (cQrData.size() != 1) {
                Deserializer::convert2JException(env, e);
                return nullptr;
            }
            auto wallet = Utils::ParseWalletDescriptor(cQrData[0]);
            return Deserializer::convert2JWallet(env, wallet);
        } catch (BaseException &e) {
            Deserializer::convert2JException(env, e);
            return nullptr;
        }
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getAddressPath(JNIEnv *env, jobject thiz,
                                                                    jstring wallet_id,
                                                                    jstring address) {
    try {
        auto path = NunchukProvider::get()->nu->GetAddressPath(StringWrapper(env, wallet_id),
                                                               StringWrapper(env, address));
        return env->NewStringUTF(path.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->NewStringUTF("");
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->NewStringUTF("");
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getAddressPathBySigner(
        JNIEnv *env, jobject thiz, jstring wallet_id, jstring address, jobject signer) {
    try {
        auto path = NunchukProvider::get()->nu->GetAddressPath(
                StringWrapper(env, wallet_id),
                StringWrapper(env, address),
                Serializer::convert2CSigner(env, signer));
        return env->NewStringUTF(path.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->NewStringUTF("");
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->NewStringUTF("");
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportBCR2020010Wallet(JNIEnv *env,
                                                                            jobject thiz,
                                                                            jstring wallet_id,
                                                                            jint density) {
    try {
        auto values = NunchukProvider::get()->nu->ExportBCR2020010Wallet(
                StringWrapper(env, wallet_id),
                density
        );
        return Deserializer::convert2JListString(env, values);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createHotWallet(JNIEnv *env, jobject thiz) {
    try {
        auto wallet = NunchukProvider::get()->nu->CreateHotWallet();
        return Deserializer::convert2JWallet(env, wallet);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getMnemonicFromUnbackedUpWallet(JNIEnv *env,
                                                                                     jobject thiz,
                                                                                     jstring wallet_id) {
    try {
        std::string mnemonic = NunchukProvider::get()->nu->GetUnbackedUpWalletMnemonic(
                StringWrapper(env, wallet_id)
        );
        return env->NewStringUTF(mnemonic.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->NewStringUTF("");
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->NewStringUTF("");
    }
}
extern "C"
JNIEXPORT void JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_markHotWalletExported(JNIEnv *env,
                                                                           jobject thiz,
                                                                           jstring wallet_id) {
    try {
        auto wallet = NunchukProvider::get()->nu->GetWallet(
                StringWrapper(env, wallet_id)
        );
        if (wallet.need_backup()) {
            wallet.set_need_backup(false);
            NunchukProvider::get()->nu->UpdateWallet(wallet);
        }
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_recoverHotWallet(JNIEnv *env, jobject thiz,
                                                                      jstring mnemonic,
                                                                      jboolean replace) {
    try {
        auto wallet = NunchukProvider::get()->nu->CreateHotWallet(
                StringWrapper(env, mnemonic),
                "",
                false,
                replace
        );
        return Deserializer::convert2JWallet(env, wallet);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportBBQRWallet(JNIEnv *env, jobject thiz,
                                                                      jobject wallet,
                                                                      jint density) {
    try {
        auto cWallet = Serializer::convert2CWallet(env, wallet);
        std::vector<std::string> data = Utils::ExportBBQRWallet(cWallet, ExportFormat::DESCRIPTOR_EXTERNAL_INTERNAL, 1, density);
        return Deserializer::convert2JListString(env, data);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return Deserializer::convert2JListString(env, std::vector<std::string>());
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return Deserializer::convert2JListString(env, std::vector<std::string>());
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportWalletToPortal(JNIEnv *env, jobject thiz,
                                                                          jstring wallet_id) {
    try {
        auto wallet = NunchukProvider::get()->nu->GetWallet(StringWrapper(env, wallet_id));
        auto bsms = NunchukProvider::get()->nu->GetWalletExportData(wallet, ExportFormat::BSMS);
        auto portalData = Utils::ParseBSMSData(bsms);
        return Deserializer::convert2JBSMSData(env, portalData);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
extern "C"
JNIEXPORT jint JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getAddressIndex(JNIEnv *env, jobject thiz,
                                                                     jstring wallet_id,
                                                                     jstring address) {
    try {
        return NunchukProvider::get()->nu->GetAddressIndex(
                StringWrapper(env, wallet_id),
                StringWrapper(env, address)
        );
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getMostRecentlyUsedWallets(JNIEnv *env,
                                                                                jobject thiz) {
    try {
        auto wallets = NunchukProvider::get()->nu->GetWallets({OrderBy::MOST_RECENTLY_USED});
        return Deserializer::convert2JWallets(env, wallets);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}
extern "C"
JNIEXPORT jboolean JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_markAddressAsUsed(JNIEnv *env, jobject thiz,
                                                                       jstring wallet_id,
                                                                       jstring address) {
    try {
        return NunchukProvider::get()->nu->MarkAddressAsUsed(
                StringWrapper(env, wallet_id),
                StringWrapper(env, address)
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
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_cloneWallet(JNIEnv *env, jobject thiz,
                                                                 jstring wallet_id,
                                                                 jstring decoy_pin) {
    try {
        auto wallet = NunchukProvider::get()->nu->CloneWallet(
                StringWrapper(env, wallet_id),
                StringWrapper(env, decoy_pin)
        );
        return Deserializer::convert2JWallet(env, wallet);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getGlobalGroupWalletConfig(JNIEnv *env,
                                                                                jobject thiz,
                                                                                jint address_type) {
    try {
        auto config = NunchukProvider::get()->nu->GetGroupConfig();
        auto addressType = Serializer::convert2CAddressType(address_type);
        return Deserializer::convert2JFreeGroupConfig(env, config, addressType);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_updateGroupSandbox(JNIEnv *env,
                                                                        jobject thiz,
                                                                        jstring group_id,
                                                                        jstring name, jint m,
                                                                        jint n,
                                                                        jint address_type) {
    try {
        auto addressType = Serializer::convert2CAddressType(address_type);
        auto groupSandbox = NunchukProvider::get()->nu->UpdateGroup(
                StringWrapper(env, group_id),
                StringWrapper(env, name),
                m,
                n,
                addressType
        );
        return Deserializer::convert2JGroupSandbox(env, groupSandbox);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_updateGroupSandboxWithScript(JNIEnv *env,
                                                                                  jobject thiz,
                                                                                  jstring group_id,
                                                                                  jstring name,
                                                                                  jstring script_tmpl,
                                                                                  jint address_type) {
    try {
        auto addressType = Serializer::convert2CAddressType(address_type);
        auto groupSandbox = NunchukProvider::get()->nu->UpdateGroup(
                StringWrapper(env, group_id),
                StringWrapper(env, name),
                StringWrapper(env, script_tmpl),
                addressType
        );
        return Deserializer::convert2JGroupSandbox(env, groupSandbox);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createMiniscriptTemplateBySelection(
        JNIEnv *env, jobject thiz, jint multisign_type, jint m, jint n, jint new_m, jint new_n,
        jint timelock_type, jint time_unit, jlong time, jint address_type, jboolean reuse_signer) {
    try {
        Timelock::Based based;
        Timelock::Type type = Timelock::Type::LOCKTYPE_ABSOLUTE;

        if (timelock_type == 0) {
            type = Timelock::Type::LOCKTYPE_ABSOLUTE;
        } else if (timelock_type == 1) {
            type = Timelock::Type::LOCKTYPE_RELATIVE;
        }

        if (time_unit == 0) {
            based = Timelock::Based::TIME_LOCK;
        } else if (time_unit == 1) {
            based = Timelock::Based::HEIGHT_LOCK;
        }

        std::string miniscript_template;
        auto expand_time = Timelock(based, type, static_cast<int64_t>(time));
        AddressType addressType = Serializer::convert2CAddressType(address_type);
        if (multisign_type == 0) {
            miniscript_template = Utils::ExpandingMultisigMiniscriptTemplate(m, n, new_n,
                                                                             reuse_signer,
                                                                             expand_time,
                                                                             addressType);
        } else if (multisign_type == 1) {
            miniscript_template = Utils::DecayingMultisigMiniscriptTemplate(m, n, new_m,
                                                                            reuse_signer,
                                                                            expand_time,
                                                                            addressType);
        } else if (multisign_type == 2) {
            miniscript_template = Utils::FlexibleMultisigMiniscriptTemplate(m, n, new_m, new_n,
                                                                            reuse_signer,
                                                                            expand_time,
                                                                            addressType);
        } else if (multisign_type == 3) {
            miniscript_template = Utils::ZenHodlMiniscriptTemplate(m, n,expand_time,addressType);
        } else {
            return env->NewStringUTF("");
        }

        return env->NewStringUTF(miniscript_template.c_str());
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getTimelockTemplate(
        JNIEnv *env, jobject thiz, jint timelock_type, jint time_unit, jlong time) {
    try {
        Timelock::Based based;
        Timelock::Type type = Timelock::Type::LOCKTYPE_ABSOLUTE;

        if (timelock_type == 0) {
            type = Timelock::Type::LOCKTYPE_ABSOLUTE;
        } else if (timelock_type == 1) {
            type = Timelock::Type::LOCKTYPE_RELATIVE;
        }

        if (time_unit == 0) {
            based = Timelock::Based::TIME_LOCK;
        } else if (time_unit == 1) {
            based = Timelock::Based::HEIGHT_LOCK;
        }

        auto timelock = Timelock(based, type, static_cast<int64_t>(time));
        std::string miniscript = timelock.to_miniscript();

        return env->NewStringUTF(miniscript.c_str());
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createMiniscriptTemplateByCustom(JNIEnv *env,
                                                                                      jobject thiz,
                                                                                      jstring input,
                                                                                      jint address_type) {
    try {
        std::string miniscript_template;
        std::string error;
        bool is_valid_tapscript = false;
        bool is_valid_policy = false;
        bool is_valid_miniscript_template = false;
        std::string user_input = StringWrapper(env, input);
        AddressType addressType = Serializer::convert2CAddressType(address_type);

        if (Utils::IsValidMiniscriptTemplate(user_input, addressType)) {
            miniscript_template = user_input;
            is_valid_miniscript_template = true;
        } else if (Utils::IsValidPolicy(user_input)) {
            miniscript_template = Utils::PolicyToMiniscript(user_input, {}, addressType);
            is_valid_policy = true;
        } else if (Utils::IsValidTapscriptTemplate(user_input, error)) {
            miniscript_template = user_input;
            is_valid_tapscript = true;
        } else {
            miniscript_template = "";
        }

        return Deserializer::convert2JMiniscriptTemplateResult(env, miniscript_template, is_valid_tapscript, is_valid_policy, is_valid_miniscript_template);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getScriptNodeFromMiniscript(JNIEnv *env,
                                                                                 jobject thiz,
                                                                                 jstring miniscript_template) {
    try {
        std::map<std::string, SingleSigner> signers{};
        std::vector<std::string> keypath;
        ScriptNode script_node = Utils::GetScriptNode(StringWrapper(env, miniscript_template), keypath);

        return Deserializer::convert2JScriptNodeResult(env, script_node, keypath);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createMiniscriptWallet(JNIEnv *env,
                                                                            jobject thiz,
                                                                            jstring miniscript_template,
                                                                            jobject signer_map,
                                                                            jstring name,
                                                                            jstring description,
                                                                            jint address_type,
                                                                            jboolean allow_used_signer,
                                                                            jstring decoy_pin) {
    try {
        auto signerMap = Serializer::convert2CSignerMap(env, signer_map);
        StringWrapper cMiniscriptTemplate(env, miniscript_template);
        auto cAddressType = Serializer::convert2CAddressType(address_type);

        auto wallet = NunchukProvider::get()->nu->CreateMiniscriptWallet(
                StringWrapper(env, name),
                cMiniscriptTemplate,
                signerMap,
                cAddressType,
                StringWrapper(env, description),
                allow_used_signer,
                StringWrapper(env, decoy_pin)
        );
        return Deserializer::convert2JWallet(env, wallet);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getWalletDescriptor(JNIEnv *env, jobject thiz,
                                                                         jstring wallet_id,
                                                                         jint descriptor_path) {
    try {
        auto descriptor = NunchukProvider::get()->nu->GetWallet(
                StringWrapper(env, wallet_id)
        ).get_descriptor(Serializer::convert2CDescriptorPath(descriptor_path));
        return env->NewStringUTF(descriptor.c_str());
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->NewStringUTF("");
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->NewStringUTF("");
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getSpendableNowAmount(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id
) {
    try {
        std::string c_wallet_id = StringWrapper(env, wallet_id);
        auto wallet = NunchukProvider::get()->nu->GetWallet(c_wallet_id);
        std::vector<UnspentOutput> coins = NunchukProvider::get()->nu->GetUnspentOutputs(c_wallet_id);
        int64_t max_lock_value;
        std::vector<UnspentOutput> locked_coins = nunchuk::Utils::GetTimelockedCoins(
            wallet.get_miniscript(),
            coins,
            max_lock_value,
            NunchukProvider::get()->nu->GetChainTip()
        );

        // If no locked coins, all coins are spendable now
        if (locked_coins.empty()) {
            return Deserializer::convert2JAmount(env, -1);
        }

        // Calculate spendable amount: total - locked
        int64_t total_amount = 0;
        for (const auto& coin : coins) {
            total_amount += coin.get_amount();
        }

        int64_t locked_amount = 0;
        for (const auto& locked_coin : locked_coins) {
            locked_amount += locked_coin.get_amount();
        }

        int64_t spendable_amount = total_amount - locked_amount;
        return Deserializer::convert2JAmount(env, spendable_amount);

    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return env->ExceptionOccurred();
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return env->ExceptionOccurred();
    }
}
extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createLiquidWalletFromSigner(
        JNIEnv *env,
        jobject thiz,
        jobject signer
) {
    try {
        SingleSigner c_signer = Serializer::convert2CSigner(env, signer);
        Wallet wallet = NunchukProvider::get()->nu->CreateLiquidWallet(c_signer);
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] createLiquidWalletFromSigner error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createLiquidWalletFromMnemonic(
        JNIEnv *env,
        jobject thiz,
        jstring mnemonic,
        jstring passphrase
) {
    try {
        Wallet wallet = NunchukProvider::get()->nu->CreateLiquidWallet(
                StringWrapper(env, mnemonic),
                StringWrapper(env, passphrase)
        );
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] createLiquidWalletFromMnemonic error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_draftLiquidTransaction(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jobject outputs,
        jobject fee_rate,
        jboolean subtract_fee_from_amount
) {
    try {
        auto c_outputs = Serializer::convert2CLiquidOutputs(env, outputs);
        Amount c_fee_rate = Serializer::convert2CAmount(env, fee_rate);
        auto tx = NunchukProvider::get()->nu->DraftLiquidTransaction(
                StringWrapper(env, wallet_id),
                c_outputs,
                c_fee_rate,
                subtract_fee_from_amount
        );
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] draftLiquidTransaction error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_createLiquidTransaction(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jobject outputs,
        jobject fee_rate,
        jstring memo,
        jboolean subtract_fee_from_amount
) {
    try {
        auto c_outputs = Serializer::convert2CLiquidOutputs(env, outputs);
        Amount c_fee_rate = Serializer::convert2CAmount(env, fee_rate);
        auto tx = NunchukProvider::get()->nu->CreateLiquidTransaction(
                StringWrapper(env, wallet_id),
                c_outputs,
                c_fee_rate,
                StringWrapper(env, memo),
                subtract_fee_from_amount
        );
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] createLiquidTransaction error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_signLiquidTransaction(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jstring tx_id,
        jobject device
) {
    try {
        Device c_device = Serializer::convert2CDevice(env, device);
        auto tx = NunchukProvider::get()->nu->SignLiquidTransaction(
                StringWrapper(env, wallet_id),
                StringWrapper(env, tx_id),
                c_device
        );
        return Deserializer::convert2JTransaction(env, tx);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] signLiquidTransaction error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_estimateFeeForLiquidTransaction(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jobject outputs,
        jobject fee_rate,
        jboolean subtract_fee_from_amount
) {
    try {
        auto c_outputs = Serializer::convert2CLiquidOutputs(env, outputs);
        Amount c_fee_rate = Serializer::convert2CAmount(env, fee_rate);
        Amount fee = NunchukProvider::get()->nu->EstimateFeeForLiquidTransaction(
                StringWrapper(env, wallet_id),
                c_outputs,
                c_fee_rate,
                subtract_fee_from_amount
        );
        return Deserializer::convert2JAmount(env, fee);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getAddressAssets(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jstring address
) {
    try {
        auto assets = NunchukProvider::get()->nu->GetAddressAssets(
                StringWrapper(env, wallet_id),
                StringWrapper(env, address)
        );
        return Deserializer::convert2JAssetAmountMap(env, assets);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] getAddressAssets error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jobject JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_getAssetBalance(
        JNIEnv *env,
        jobject thiz,
        jstring wallet_id,
        jstring asset_id_hex
) {
    try {
        Wallet wallet = NunchukProvider::get()->nu->GetWallet(StringWrapper(env, wallet_id));
        AssetId asset = Serializer::convert2CAssetId(env, asset_id_hex);
        Amount amount = wallet.get_asset_balance(asset);
        return Deserializer::convert2JAmount(env, amount);
    } catch (BaseException &e) {
        syslog(LOG_DEBUG, "[JNI] getAssetBalance error::%s", e.what());
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_exportBip138Wallet(JNIEnv *env, jobject thiz,
                                                                        jstring wallet_id) {
    try {
        auto backup = NunchukProvider::get()->nu->ExportBip138Wallet(StringWrapper(env, wallet_id));
        return env->NewStringUTF(backup.c_str());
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_importBip138Wallet(JNIEnv *env, jobject thiz,
                                                                        jstring backup,
                                                                        jstring signer_id,
                                                                        jstring name,
                                                                        jstring description) {
    try {
        auto wallet = NunchukProvider::get()->nu->ImportBip138Wallet(
                StringWrapper(env, backup),
                StringWrapper(env, signer_id),
                StringWrapper(env, name),
                StringWrapper(env, description)
        );
        return Deserializer::convert2JWallet(env, wallet);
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
Java_com_nunchuk_android_nativelib_LibNunchukAndroid_recoverBip138Wallet(JNIEnv *env, jobject thiz,
                                                                         jstring backup,
                                                                         jstring name,
                                                                         jstring description,
                                                                         jobject listener) {
    try {
        // libnunchuk calls progress synchronously on this thread, so env and listener stay valid.
        jclass clazz = env->GetObjectClass(listener);
        jmethodID on_progress = env->GetMethodID(clazz, "onProgress", "(II)Z");
        env->DeleteLocalRef(clazz);
        if (on_progress == nullptr) return nullptr;  // NoSuchMethodError is pending
        auto wallet = NunchukProvider::get()->nu->RecoverBip138Wallet(
                StringWrapper(env, backup),
                StringWrapper(env, name),
                StringWrapper(env, description),
                [env, listener, on_progress](int checked, int total) {
                    jboolean go_on = env->CallBooleanMethod(listener, on_progress, (jint) checked,
                                                            (jint) total);
                    if (env->ExceptionCheck()) {
                        env->ExceptionClear();
                        return false;
                    }
                    return go_on == JNI_TRUE;
                }
        );
        return Deserializer::convert2JWallet(env, wallet);
    } catch (BaseException &e) {
        Deserializer::convert2JException(env, e);
        return nullptr;
    } catch (std::exception &e) {
        Deserializer::convertStdException2JException(env, e);
        return nullptr;
    }
}
