/**************************************************************************
 * This file is part of the Nunchuk software (https://nunchuk.io/)        *							          *
 * Copyright (C) 2022 Nunchuk								              *
 *                                                                        *
 * This program is free software; you can redistribute it and/or          *
 * modify it under the terms of the GNU General Public License            *
 * as published by the Free Software Foundation; either version 3         *
 * of the License, or (at your option) any later version.                 *
 *                                                                        *
 * This program is distributed in the hope that it will be useful,        *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of         *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the          *
 * GNU General Public License for more details.                           *
 *                                                                        *
 * You should have received a copy of the GNU General Public License      *
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.  *
 *                                                                        *
 **************************************************************************/

package com.nunchuk.android.nativelib

import android.nfc.NdefRecord
import android.nfc.tech.IsoDep
import com.nunchuk.android.callbacks.Bip138RecoverProgress
import com.nunchuk.android.exception.NCNativeException
import com.nunchuk.android.satochip.SatochipCard
import com.nunchuk.android.satochip.SatochipProgress
import com.nunchuk.android.model.Amount
import com.nunchuk.android.model.BSMSData
import com.nunchuk.android.model.BitBoxBackup
import com.nunchuk.android.model.BitBoxDeviceInfo
import com.nunchuk.android.model.BitBoxFirmwareInfo
import com.nunchuk.android.model.BitBoxInitializeResult
import com.nunchuk.android.model.BitBoxStep
import com.nunchuk.android.model.BtcUri
import com.nunchuk.android.model.CardStatus
import com.nunchuk.android.model.CoinCollection
import com.nunchuk.android.model.CoinTag
import com.nunchuk.android.model.CoinsGroup
import com.nunchuk.android.model.ColdCardHealth
import com.nunchuk.android.model.Device
import com.nunchuk.android.model.DraftRollOverTransaction
import com.nunchuk.android.model.FreeGroupMessage
import com.nunchuk.android.model.FreeGroupWalletConfig
import com.nunchuk.android.model.GlobalGroupWalletConfig
import com.nunchuk.android.model.GroupDummyTransaction
import com.nunchuk.android.model.GroupTransactionState
import com.nunchuk.android.model.GroupPlatformKeyPolicies
import com.nunchuk.android.model.GroupPlatformKeyPolicyUpdateRequirement
import com.nunchuk.android.model.GroupSandbox
import com.nunchuk.android.model.GroupWalletAlert
import com.nunchuk.android.model.KeySetStatus
import com.nunchuk.android.model.MasterSigner
import com.nunchuk.android.model.MiniscriptTemplateResult
import com.nunchuk.android.model.NunchukMatrixEvent
import com.nunchuk.android.model.PairAmount
import com.nunchuk.android.model.PrimaryKey
import com.nunchuk.android.model.ReusedAddress
import com.nunchuk.android.model.LedgerStep
import com.nunchuk.android.model.RoomTransaction
import com.nunchuk.android.model.RoomWallet
import com.nunchuk.android.model.SatsCardSlot
import com.nunchuk.android.model.SatsCardStatus
import com.nunchuk.android.model.ScriptNodeResult
import com.nunchuk.android.model.SignedMessage
import com.nunchuk.android.model.SigningPath
import com.nunchuk.android.model.SingleSigner
import com.nunchuk.android.model.TapSignerStatus
import com.nunchuk.android.model.Transaction
import com.nunchuk.android.model.TxInput
import com.nunchuk.android.model.UnspentOutput
import com.nunchuk.android.model.Wallet
import com.nunchuk.android.model.bridge.WalletBridge
import com.nunchuk.android.type.HealthStatus
import com.nunchuk.android.type.MiniscriptTimelockBased
import com.nunchuk.android.type.SignerTag
import com.nunchuk.android.type.SignerType

internal const val LIB_NAME = "nunchuk-android"

internal class LibNunchukAndroid {

    @Throws(NCNativeException::class)
    external fun initNunchuk(
        chain: Int,
        hwiPath: String,
        enableProxy: Boolean,
        proxyHost: String,
        proxyPort: Int,
        proxyUsername: String,
        proxyPassword: String,
        electrumServers: List<String>,
        liquidServers: List<String>,
        backendType: Int,
        storagePath: String,
        passphrase: String,
        accountId: String,
        deviceId: String,
        decoyPin: String,
        baseApiUrl: String,
        internalEncryptKey: ByteArray,
        recoveryMode: Boolean,
    )

    @Throws(NCNativeException::class)
    external fun recoveryMode(value: Boolean)

    @Throws(NCNativeException::class)
    external fun registerGlobalListener()

    @Throws(NCNativeException::class)
    external fun startConsumeGroupEvent()

    @Throws(NCNativeException::class)
    external fun stopConsumeGroupEvent()

    @Throws(NCNativeException::class)
    external fun createSigner(
        name: String,
        xpub: String,
        publicKey: String,
        derivationPath: String,
        masterFingerprint: String,
        type: SignerType,
        tags: List<SignerTag>,
        replace: Boolean,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun parseKeystoneSigner(
        qrData: String,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun createSoftwareSigner(
        name: String,
        mnemonic: String,
        passphrase: String = "",
        isPrimary: Boolean,
        replace: Boolean,
        primaryDecoyPin: String
    ): MasterSigner

    @Throws(NCNativeException::class)
    external fun getRemoteSigners(): List<SingleSigner>

    @Throws(NCNativeException::class)
    external fun createWallet(
        name: String,
        totalRequireSigns: Int,
        signers: List<SingleSigner>,
        addressType: Int,
        isEscrow: Boolean,
        description: String,
        decoyPin: String,
        disableValueKeyset: Boolean
    ): Wallet

    @Throws(NCNativeException::class)
    external fun createLiquidWalletFromSigner(signer: SingleSigner): Wallet

    @Throws(NCNativeException::class)
    external fun createLiquidWalletFromMnemonic(mnemonic: String, passphrase: String): Wallet

    @Throws(NCNativeException::class)
    external fun draftLiquidTransaction(
        walletId: String,
        outputs: Map<String, Map<String, Amount>>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun createLiquidTransaction(
        walletId: String,
        outputs: Map<String, Map<String, Amount>>,
        feeRate: Amount,
        memo: String,
        subtractFeeFromAmount: Boolean,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun estimateFeeForLiquidTransaction(
        walletId: String,
        outputs: Map<String, Map<String, Amount>>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
    ): Amount

    @Throws(NCNativeException::class)
    external fun signLiquidTransaction(
        walletId: String,
        txId: String,
        device: Device,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun getAddressAssets(walletId: String, address: String): Map<String, Amount>

    @Throws(NCNativeException::class)
    external fun getAssetBalance(walletId: String, assetIdHex: String): Amount

    @Throws(NCNativeException::class)
    external fun getUSDTAssetId(): String

    @Throws(NCNativeException::class)
    external fun getLBTCAssetId(): String

    @Throws(NCNativeException::class)
    external fun getWallets(): List<Wallet>

    @Throws(NCNativeException::class)
    external fun getMostRecentlyUsedWallets(): List<Wallet>

    @Throws(NCNativeException::class)
    external fun deleteRemoteSigner(masterFingerprint: String, derivationPath: String)

    @Throws(NCNativeException::class)
    external fun updateRemoteSigner(signer: SingleSigner)

    @Throws(NCNativeException::class)
    external fun draftWallet(
        name: String,
        totalRequireSigns: Int,
        signers: List<SingleSigner>,
        addressType: Int,
        isEscrow: Boolean,
        description: String,
    ): String

    @Throws(NCNativeException::class)
    external fun exportWallet(
        walletId: String,
        filePath: String,
        format: Int,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun importKeystoneWallet(
        qrData: List<String>,
        description: String,
    ): Wallet

    @Throws(NCNativeException::class)
    external fun getWallet(walletId: String): Wallet

    @Throws(NCNativeException::class)
    external fun updateWallet(wallet: WalletBridge): Boolean

    @Throws(NCNativeException::class)
    external fun exportKeystoneWallet(walletId: String, density: Int): List<String>

    @Throws(NCNativeException::class)
    external fun exportBCR2020010Wallet(walletId: String, density: Int): List<String>

    @Throws(NCNativeException::class)
    external fun generateMnemonic(count: Int): String

    @Throws(NCNativeException::class)
    external fun getBip39WordList(): List<String>

    @Throws(NCNativeException::class)
    external fun checkMnemonic(mnemonic: String): Boolean

    @Throws(NCNativeException::class)
    external fun getMasterSigner(masterSignerId: String): MasterSigner

    @Throws(NCNativeException::class)
    external fun getMasterSigners(): List<MasterSigner>

    @Throws(NCNativeException::class)
    external fun getSignersFromMasterSigner(masterSignerId: String): List<SingleSigner>

    @Throws(NCNativeException::class)
    external fun deleteMasterSigner(masterSignerId: String): Boolean

    @Throws(NCNativeException::class)
    external fun updateMasterSigner(masterSigner: MasterSigner): Boolean

    @Throws(NCNativeException::class)
    external fun getUnusedSignerFromMasterSigner(
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun getDefaultSignerFromMasterSigner(
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun broadcastTransaction(walletId: String, txId: String): Transaction

    @Throws(NCNativeException::class)
    external fun createTransaction(
        walletId: String,
        outputs: Map<String, Amount>,
        memo: String,
        inputs: List<TxInput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
        replaceTxId: String,
        antiFeeSniping: Boolean,
        useScriptPath: Boolean,
        signingPath: SigningPath? = null
    ): Transaction

    @Throws(NCNativeException::class)
    external fun createInheritanceClaimTransaction(
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        isDraft: Boolean,
        bsms: String? = null,
        subtractFeeFromAmount: Boolean = true,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun decodeTx(
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        subtractFeeFromAmount: Boolean = true,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun signSoftwarePsbt(
        masterSignerId: String,
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        subtractFeeFromAmount: Boolean = true,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun signTapSignerPsbt(
        isoDep: IsoDep,
        cvc: String,
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        subtractFeeFromAmount: Boolean = true,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun draftTransaction(
        walletId: String,
        outputs: Map<String, Amount>,
        inputs: List<TxInput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
        replaceTxId: String,
        useScriptPath: Boolean,
        signingPath: SigningPath? = null
    ): Transaction

    @Throws(NCNativeException::class)
    external fun draftRbfTransaction(
        walletId: String,
        feeRate: Amount,
        replaceTxId: String,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun deleteTransaction(walletId: String, txId: String): Boolean

    @Throws(NCNativeException::class)
    external fun exportKeystoneTransaction(
        walletId: String,
        txId: String,
        density: Int,
    ): List<String>

    @Throws(NCNativeException::class)
    external fun exportTransaction(walletId: String, txId: String, filePath: String): Boolean

    @Throws(NCNativeException::class)
    external fun getTransaction(walletId: String, txId: String): Transaction

    @Throws(NCNativeException::class)
    external fun replaceTransaction(
        walletId: String,
        txId: String,
        newFeeRate: Amount,
        antiFeeSniping: Boolean,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun importTransaction(walletId: String, filePath: String): Transaction

    @Throws(NCNativeException::class)
    external fun getTransactionHistory(walletId: String, count: Int, skip: Int): List<Transaction>

    @Throws(NCNativeException::class)
    external fun importKeystoneTransaction(walletId: String, qrData: List<String>): Transaction

    @Throws(NCNativeException::class)
    external fun updateTransactionMemo(walletId: String, txId: String, newMemo: String): Boolean

    @Throws(NCNativeException::class)
    external fun updateTransaction(
        walletId: String,
        txId: String,
        newTxId: String,
        rawTx: String,
        rejectMsg: String,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun signTransaction(walletId: String, txId: String, device: Device): Transaction

    @Throws(NCNativeException::class)
    external fun signAirgapTransaction(
        initEventId: String,
        masterSignerId: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun exportTransactionHistory(walletId: String, filePath: String, format: Int)

    @Throws(NCNativeException::class)
    external fun getAddresses(walletId: String, used: Boolean, internal: Boolean): List<String>

    @Throws(NCNativeException::class)
    external fun getAddressBalance(walletId: String, address: String): Amount

    @Throws(NCNativeException::class)
    external fun getUnspentOutputs(walletId: String): List<UnspentOutput>

    @Throws(NCNativeException::class)
    external fun newAddress(walletId: String, internal: Boolean): String

    @Throws(NCNativeException::class)
    external fun valueFromAmount(amount: Amount): String

    @Throws(NCNativeException::class)
    external fun estimateFee(type: Int): Amount

    @Throws(NCNativeException::class)
    external fun isValidAddress(address: String): Boolean

    @Throws(NCNativeException::class)
    external fun isSilentPaymentAddress(address: String): Boolean

    @Throws(NCNativeException::class)
    external fun isLiquidAddress(address: String): Boolean

    @Throws(NCNativeException::class)
    external fun getDevices(): List<Device>

    @Throws(NCNativeException::class)
    external fun getChainTip(liquid: Boolean): Int

    @Throws(NCNativeException::class)
    external fun sendSignerPassphrase(masterSignerId: String, passphrase: String)

    @Throws(NCNativeException::class)
    external fun clearSignerPassphrase(masterSignerId: String)

    @Throws(NCNativeException::class)
    external fun isValidSignerPassphrase(masterSignerId: String, passphrase: String): Boolean

    @Throws(NCNativeException::class)
    external fun getSignerMnemonic(signerId: String, passphrase: String = ""): String

    @Throws(NCNativeException::class)
    external fun getSignerMasterXprv(signerId: String): String

    @Throws(NCNativeException::class)
    external fun hasSignerMnemonic(signerId: String): Boolean

    @Throws(NCNativeException::class)
    external fun hasSignerMasterXprv(signerId: String): Boolean

    @Throws(NCNativeException::class)
    external fun deleteWallet(walletId: String): Boolean

    // SHARED WALLET
    @Throws(NCNativeException::class)
    external fun initSharedWallet(
        roomId: String,
        name: String,
        requireSigns: Int,
        totalSigns: Int,
        addressType: Int,
        isEscrow: Boolean,
        des: String,
        signers: List<SingleSigner>,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun joinSharedWallet(roomId: String, signer: SingleSigner): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun leaveSharedWallet(
        roomId: String,
        joinEventId: String,
        reason: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun cancelSharedWallet(roomId: String, reason: String): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun createSharedWallet(roomId: String): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun consumeEvent(event: NunchukMatrixEvent)

    @Throws(NCNativeException::class)
    external fun hasRoomWallet(roomId: String): Boolean

    @Throws(NCNativeException::class)
    external fun getRoomWallet(roomId: String): RoomWallet

    @Throws(NCNativeException::class)
    external fun getAllRoomWallets(): List<RoomWallet>

    @Throws(NCNativeException::class)
    external fun initRoomTransaction(
        roomId: String,
        outputs: Map<String, Amount>,
        memo: String,
        inputs: List<UnspentOutput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun signRoomTransaction(
        initEventId: String,
        device: Device,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun rejectRoomTransaction(
        initEventId: String,
        reason: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun cancelRoomTransaction(
        initEventId: String,
        reason: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun broadcastRoomTransaction(
        initEventId: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun getRoomTransaction(
        initEventId: String,
    ): RoomTransaction

    @Throws(NCNativeException::class)
    external fun getPendingTransactions(
        roomId: String,
    ): List<RoomTransaction>

    @Throws(NCNativeException::class)
    external fun getTransactionId(
        eventId: String,
    ): String

    @Throws(NCNativeException::class)
    external fun consumeSyncEvent(
        event: NunchukMatrixEvent,
    )

    @Throws(NCNativeException::class)
    external fun enableAutoBackUp(
        enable: Boolean,
    )

    @Throws(NCNativeException::class)
    external fun registerAutoBackUp(
        syncRoomId: String,
        accessToken: String,
    )

    @Throws(NCNativeException::class)
    external fun uploadFileCallback(
        fileJsonInfo: String,
        fileUrl: String,
    )

    @Throws(NCNativeException::class)
    external fun registerDownloadFileBackup()

    @Throws(NCNativeException::class)
    external fun downloadFileCallback(
        fileJsonInfo: String,
        fileData: ByteArray,
    )

    @Throws(NCNativeException::class)
    external fun writeFileCallback(
        fileJsonInfo: String,
        fileData: String,
    )

    @Throws(NCNativeException::class)
    external fun importWallet(filePath: String, name: String, description: String): Wallet

    @Throws(NCNativeException::class)
    external fun parsePassportSigners(qrData: List<String>): List<SingleSigner>

    @Throws(NCNativeException::class)
    external fun handleJadePinQR(qrData: List<String>): String

    @Throws(NCNativeException::class)
    external fun exportJadePinQR(pin: String, fragmentLen: Int): List<String>

    @Throws(NCNativeException::class)
    external fun healthCheckMasterSigner(
        fingerprint: String,
        message: String,
        signature: String,
        path: String,
    ): HealthStatus

    @Throws(NCNativeException::class)
    external fun healthCheckSingleSigner(
        signer: SingleSigner,
        message: String,
        signature: String,
    ): HealthStatus

    @Throws(NCNativeException::class)
    external fun sendErrorEvent(
        roomId: String,
        platform: String,
        code: String,
        message: String,
    )

    @Throws(NCNativeException::class)
    external fun getMatrixEvent(
        eventId: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun backup()

    @Throws(NCNativeException::class)
    external fun tapSignerStatus(
        isoDep: IsoDep,
    ): TapSignerStatus

    @Throws(NCNativeException::class)
    external fun initTapSigner(
        isoDep: IsoDep,
        oldCvc: String,
        chainCode: String,
    )

    @Throws(NCNativeException::class)
    external fun createTapSigner(
        isoDep: IsoDep,
        cvc: String,
        name: String,
        replace: Boolean
    ): MasterSigner

    @Throws(NCNativeException::class)
    external fun signTransactionByTapSigner(
        isoDep: IsoDep,
        cvc: String,
        walletId: String,
        txId: String,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun signRoomTransactionByTapSigner(
        isoDep: IsoDep,
        cvc: String,
        initEventId: String,
    ): NunchukMatrixEvent

    @Throws(NCNativeException::class)
    external fun getBackupTapSignerKey(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
    ): TapSignerStatus

    @Throws(NCNativeException::class)
    external fun changeCvcTapSigner(
        isoDep: IsoDep,
        oldCvc: String,
        newCvc: String,
        masterSignerId: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun healthCheckTapSigner(
        isoDep: IsoDep,
        cvc: String,
        fingerprint: String,
        message: String,
        signature: String,
        path: String,
    ): HealthStatus

    @Throws(NCNativeException::class)
    external fun waitTapSigner(
        isoDep: IsoDep,
    ): TapSignerStatus

    @Throws(NCNativeException::class)
    external fun generateRandomChainCode(): String

    @Throws(NCNativeException::class)
    external fun tapSignerTopUpXpub(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
    )

    @Throws(NCNativeException::class)
    external fun cacheDefaultTapsignerMasterSignerXPub(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
    )

    @Throws(NCNativeException::class)
    external fun getTapSignerStatusFromMasterSigner(
        masterSignerId: String,
    ): TapSignerStatus

    @Throws(NCNativeException::class)
    external fun decryptBackUpKey(
        backUpKey: String,
        decryptionKey: String,
        rawName: String,
    ): MasterSigner

    @Throws(NCNativeException::class)
    external fun importTapsignerMasterSignerContent(
        content: ByteArray,
        backUpKey: String,
        rawName: String,
    ): MasterSigner

    @Throws(NCNativeException::class)
    external fun importBackupKeyContent(
        content: ByteArray,
        backUpKey: String,
        rawName: String,
    ): MasterSigner

    @Throws(NCNativeException::class)
    external fun parseWalletDescriptor(content: String): Wallet

    @Throws(NCNativeException::class)
    external fun parseKeystoneWallet(chain: Int, qrData: List<String>): Wallet?

    @Throws(NCNativeException::class)
    external fun hasSigner(signer: SingleSigner): Boolean

    @Throws(NCNativeException::class)
    external fun getSigner(signer: SingleSigner): SingleSigner

    @Throws(NCNativeException::class)
    external fun getSatsCardStatus(
        isoDep: IsoDep,
    ): SatsCardStatus

    @Throws(NCNativeException::class)
    external fun setupSatsCard(
        isoDep: IsoDep,
        cvc: String,
        chainCode: String,
    ): SatsCardStatus

    @Throws(NCNativeException::class)
    external fun loadSatsCardSlotsBalance(
        slots: List<SatsCardSlot>,
    ): List<SatsCardSlot>

    @Throws(NCNativeException::class)
    external fun unsealSatsCard(
        isoDep: IsoDep,
        cvc: String,
        slot: SatsCardSlot,
    ): SatsCardSlot

    @Throws(NCNativeException::class)
    external fun sweepBalance(
        slots: List<SatsCardSlot>,
        address: String,
        feeRate: Int,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun draftSatscardTransaction(
        slots: List<SatsCardSlot>,
        address: String,
        feeRate: Int,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun getSlotKeys(
        isoDep: IsoDep,
        cvc: String,
        slots: List<SatsCardSlot>,
    ): List<SatsCardSlot>

    @Throws(NCNativeException::class)
    external fun getAutoCardStatus(
        isoDep: IsoDep,
    ): CardStatus

    @Throws(NCNativeException::class)
    external fun waitAutoCard(
        isoDep: IsoDep,
    )

    @Throws(NCNativeException::class)
    external fun loadTransaction(
        txId: String,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun getMk4Signers(
        records: Array<NdefRecord>,
    ): List<SingleSigner>

    @Throws(NCNativeException::class)
    external fun createMk4Signer(
        signer: SingleSigner,
        replaced: Boolean,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun exportWalletToMk4(
        walletId: String,
    ): Array<NdefRecord>

    @Throws(NCNativeException::class)
    external fun sendDataToMk4(
        data: String,
    ): Array<NdefRecord>

    @Throws(NCNativeException::class)
    external fun exportWalletToBsmsById(
        walletId: String,
    ): String

    @Throws(NCNativeException::class)
    external fun exportBip138Wallet(walletId: String): String

    @Throws(NCNativeException::class)
    external fun importBip138Wallet(
        backup: String,
        signerId: String,
        name: String,
        description: String,
    ): Wallet

    @Throws(NCNativeException::class)
    external fun recoverBip138Wallet(
        backup: String,
        name: String,
        description: String,
        progress: Bip138RecoverProgress,
    ): Wallet

    @Throws(NCNativeException::class)
    external fun exportWalletToQRDescriptor(
        walletId: String,
    ): String

    @Throws(NCNativeException::class)
    external fun exportWalletToBsms(
        wallet: WalletBridge,
    ): String

    @Throws(NCNativeException::class)
    external fun exportPsbtToMk4(
        walletId: String,
        txId: String,
    ): Array<NdefRecord>

    @Throws(NCNativeException::class)
    external fun exportRawPsbtToMk4(
        psbt: String,
    ): Array<NdefRecord>

    @Throws(NCNativeException::class)
    external fun importTransactionFromMk4(
        walletId: String,
        records: Array<NdefRecord>,
    ): Transaction?

    @Throws(NCNativeException::class)
    external fun getPsbtFromMk4(records: Array<NdefRecord>): String?

    @Throws(NCNativeException::class)
    external fun importWalletFromMk4(
        chain: Int,
        records: Array<NdefRecord>,
    ): Wallet?

    @Throws(NCNativeException::class)
    external fun parseWalletFromMk4(
        chain: Int,
        records: Array<NdefRecord>,
    ): Wallet?

    @Throws(NCNativeException::class)
    external fun getColdCardWallets(records: Array<NdefRecord>): List<Wallet>?

    @Throws(NCNativeException::class)
    external fun createWallet2(wallet: WalletBridge): Wallet

    @Throws(NCNativeException::class)
    external fun getPrimaryKeyAddress(
        mnemonic: String,
        passphrase: String,
    ): String?

    @Throws(NCNativeException::class)
    external fun signLoginMessage(
        mnemonic: String,
        passphrase: String,
        message: String,
    ): String?

    @Throws(NCNativeException::class)
    external fun signLoginMessageImpl(
        masterSignerId: String,
        message: String,
    ): String?

    @Throws(NCNativeException::class)
    external fun getMasterFingerprint(
        mnemonic: String,
        passphrase: String,
    ): String?

    @Throws(NCNativeException::class)
    external fun getPrimaryKeys(chain: Int, storagePath: String): List<PrimaryKey>

    @Throws(NCNativeException::class)
    external fun parseBtcUri(
        uri: String,
    ): BtcUri

    @Throws(NCNativeException::class)
    external fun setSelectedWallet(walletId: String): Boolean

    @Throws(NCNativeException::class)
    external fun deletePrimaryKey(): Boolean

    @Throws(NCNativeException::class)
    external fun generateColdCardHealthCheckMessage(
        derivationPath: String,
        message: String?,
    ): Array<NdefRecord>

    @Throws(NCNativeException::class)
    external fun generateColdCardHealthCheckMessageString(
        derivationPath: String,
        message: String = "",
        addressType: Int = 1,
    ): String

    @Throws(NCNativeException::class)
    external fun extractColdcardMessageSignatureFromQr(qrData: List<String>): String

    @Throws(NCNativeException::class)
    external fun extractColdcardMessageSignature(value: String): String

    @Throws(NCNativeException::class)
    external fun generatePassportMessageSigning(
        derivationPath: String,
        message: String,
        addressType: Int = 1,
    ): String

    @Throws(NCNativeException::class)
    external fun generateKruxMessageSigning(
        derivationPath: String,
        message: String,
        addressType: Int = 1,
    ): String

    @Throws(NCNativeException::class)
    external fun extractMessageSignature(value: String): String

    @Throws(NCNativeException::class)
    external fun extractMessageSignatureFromQr(qrData: List<String>): String

    @Throws(NCNativeException::class)
    external fun generateMessageSigningQR(
        derivationPath: String,
        message: String,
    ): List<String>

    @Throws(NCNativeException::class)
    external fun exportBitcoinSignedMessage(
        message: String,
        address: String,
        signature: String,
    ): String

    @Throws(NCNativeException::class)
    external fun exportBBQRJSON(
        value: String,
        minVersion: Int = 1,
        maxVersion: Int = 40,
    ): List<String>

    @Throws(NCNativeException::class)
    external fun healthCheckColdCard(
        signer: SingleSigner,
        records: Array<NdefRecord>,
    ): ColdCardHealth

    @Throws(NCNativeException::class)
    external fun isValidDerivationPath(path: String): Boolean

    @Throws(NCNativeException::class)
    external fun getSignerFromMasterSigner(masterSignerId: String, path: String): SingleSigner

    @Throws(NCNativeException::class)
    external fun getSignerFromMasterSignerByIndex(
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
        index: Int,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun getSignerFromTapsignerMasterSigner(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
        index: Int,
    ): SingleSigner?

    @Throws(NCNativeException::class)
    external fun parseJsonSigners(
        str: String,
        type: SignerType,
    ): List<SingleSigner>

    @Throws(NCNativeException::class)
    external fun verifyTapSignerBackup(
        backUpKey: String,
        decryptionKey: String,
        masterSignerId: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun verifyTapSignerBackupContent(
        content: ByteArray,
        backUpKey: String,
        masterSignerId: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun verifyColdCardBackup(
        data: ByteArray,
        backUpKey: String,
        masterSignerId: String,
    )

    @Throws(NCNativeException::class)
    external fun hasWallet(
        walletId: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun addTapSigner(
        cardId: String,
        xfp: String,
        name: String,
        version: String,
        brithHeight: Int,
        isTestNet: Boolean,
        replace: Boolean
    )

    // region Satochip
    @Throws(NCNativeException::class)
    external fun satochipGetMasterFingerprint(card: SatochipCard): String

    @Throws(NCNativeException::class)
    external fun satochipGetXpub(
        card: SatochipCard,
        path: String,
        isTestnet: Boolean,
        supportsTaproot: Boolean,
        supportsTaprootMultisig: Boolean,
    ): String

    @Throws(NCNativeException::class)
    external fun satochipImportSeedFromMnemonic(
        card: SatochipCard,
        mnemonic: String,
        passphrase: String,
    )

    @Throws(NCNativeException::class)
    external fun createSatochipMasterSigner(
        card: SatochipCard,
        name: String,
        progress: SatochipProgress?,
        supportsTaproot: Boolean,
        supportsTaprootMultisig: Boolean,
    ): MasterSigner

    @Throws(NCNativeException::class)
    external fun cacheSatochipMasterSignerXPub(
        card: SatochipCard,
        masterSignerId: String,
        progress: SatochipProgress?,
        supportsTaproot: Boolean,
        supportsTaprootMultisig: Boolean,
    )

    @Throws(NCNativeException::class)
    external fun getSignerFromSatochipMasterSigner(
        card: SatochipCard,
        masterSignerId: String,
        path: String,
        supportsTaproot: Boolean,
        supportsTaprootMultisig: Boolean,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun getSignerFromSatochipMasterSignerByIndex(
        card: SatochipCard,
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
        index: Int,
        supportsTaproot: Boolean,
        supportsTaprootMultisig: Boolean,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun signSatochipMessage(card: SatochipCard, signer: SingleSigner, message: String): String

    @Throws(NCNativeException::class)
    external fun signSatochipTransaction(
        card: SatochipCard,
        walletId: String,
        txId: String,
        progress: SatochipProgress?,
    ): Transaction

    @Throws(NCNativeException::class)
    external fun signSatochipPsbt(
        card: SatochipCard,
        wallet: WalletBridge,
        psbt: String,
        progress: SatochipProgress?,
    ): String

    @Throws(NCNativeException::class)
    external fun generateHealthCheckMessage(): String
    // endregion

    @Throws(NCNativeException::class)
    external fun addSatochip(xfp: String, name: String)

    @Throws(NCNativeException::class)
    external fun signerTypeFromStr(signerType: String): SignerType

    @Throws(NCNativeException::class)
    external fun importPsbt(walletId: String, psbt: String): Transaction

    @Throws(NCNativeException::class)
    external fun signHealthCheckMessage(signer: SingleSigner, messagesToSign: String): String

    @Throws(NCNativeException::class)
    external fun signHealthCheckMessageTapSigner(
        isoDep: IsoDep,
        cvc: String,
        signer: SingleSigner,
        messagesToSign: String,
    ): String

    @Throws(NCNativeException::class)
    external fun signHealthCheckMessageTapSignerSignIn(
        signer: SingleSigner,
        isoDep: IsoDep,
        cvc: String,
        messagesToSign: String,
    ): String

    @Throws(NCNativeException::class)
    external fun signMessageColdCard(derivationPath: String, messagesToSign: String): String

    @Throws(NCNativeException::class)
    external fun createRequestToken(signature: String, fingerprint: String): String

    @Throws(NCNativeException::class)
    external fun getHealthCheckMessage(body: String): String

    @Throws(NCNativeException::class)
    external fun getHealthCheckDummyTxMessage(walletId: String, body: String): String

    @Throws(NCNativeException::class)
    external fun getSignInHealthCheckDummyTxMessage(body: String): String

    @Throws(NCNativeException::class)
    external fun getDummyTx(walletId: String, message: String): Transaction

    @Throws(NCNativeException::class)
    external fun getSignInDummyTx(psbt: String): Transaction

    @Throws(NCNativeException::class)
    external fun getDummyTxByByteArray(walletId: String, fileData: ByteArray): Transaction?

    @Throws(NCNativeException::class)
    external fun getSignInDummyTxByByteArray(fileData: ByteArray): Transaction?

    @Throws(NCNativeException::class)
    external fun exportKeystoneDummyTransaction(txToSign: String, density: Int): List<String>

    @Throws(NCNativeException::class)
    external fun parseKeystoneDummyTransaction(qrs: List<String>): String

    @Throws(NCNativeException::class)
    external fun getDummyTransactionSignature(signer: SingleSigner, psbt: String): String

    external fun getColdcardSignatureFromPsbt(
        signer: SingleSigner,
        records: Array<NdefRecord>,
    ): String?

    @Throws(NCNativeException::class)
    external fun extractColdcardSignatureFromRecords(
        records: Array<NdefRecord>,
    ): String

    external fun updateTransactionSchedule(walletId: String, txId: String, broadcastTime: Long)

    @Throws(NCNativeException::class)
    external fun forceRefreshWallet(walletId: String)

    @Throws(NCNativeException::class)
    external fun analyzeQr(qrs: List<String>): Double

    @Throws(NCNativeException::class)
    external fun hashSHA256(data: String): String

    @Throws(NCNativeException::class)
    external fun lockCoin(walletId: String, txId: String, vout: Int): Boolean

    @Throws(NCNativeException::class)
    external fun unlockCoin(walletId: String, txId: String, vout: Int): Boolean

    @Throws(NCNativeException::class)
    external fun addToCoinTag(walletId: String, txId: String, tagId: Int, vout: Int): Boolean

    @Throws(NCNativeException::class)
    external fun removeFromCoinTag(walletId: String, txId: String, tagId: Int, vout: Int): Boolean

    @Throws(NCNativeException::class)
    external fun addToCoinCollection(
        walletId: String,
        txId: String,
        collectionId: Int,
        vout: Int,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun removeFromCoinCollection(
        walletId: String,
        txId: String,
        collectionId: Int,
        vout: Int,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun getCoinByTag(walletId: String, tagId: Int): List<UnspentOutput>

    @Throws(NCNativeException::class)
    external fun getCoinInCollection(walletId: String, collectionId: Int): List<UnspentOutput>

    @Throws(NCNativeException::class)
    external fun getCoinTags(walletId: String): List<CoinTag>

    @Throws(NCNativeException::class)
    external fun createCoinTag(walletId: String, name: String, color: String): CoinTag

    @Throws(NCNativeException::class)
    external fun updateCoinTag(walletId: String, coinTag: CoinTag): Boolean

    @Throws(NCNativeException::class)
    external fun deleteCoinTag(walletId: String, tagId: Int): Boolean

    @Throws(NCNativeException::class)
    external fun getCoinCollections(walletId: String): List<CoinCollection>

    @Throws(NCNativeException::class)
    external fun createCoinCollection(walletId: String, name: String): CoinCollection

    @Throws(NCNativeException::class)
    external fun updateCoinCollection(
        walletId: String,
        coinCollection: CoinCollection,
        applyToExistingCoin: Boolean
    ): Boolean

    @Throws(NCNativeException::class)
    external fun deleteCoinCollection(walletId: String, collectionId: Int): Boolean

    @Throws(NCNativeException::class)
    external fun isMyAddress(walletId: String, address: String): Boolean

    @Throws(NCNativeException::class)
    external fun exportCoinControlData(walletId: String): String

    @Throws(NCNativeException::class)
    external fun importCoinControlData(walletId: String, data: String, force: Boolean): Boolean

    @Throws(NCNativeException::class)
    external fun exportCoinControlBIP329(walletId: String): String

    @Throws(NCNativeException::class)
    external fun importCoinControlBIP329(walletId: String, data: String)

    @Throws(NCNativeException::class)
    external fun getCoinAncestry(
        walletId: String,
        txId: String,
        vout: Int,
    ): List<List<UnspentOutput>>

    @Throws(NCNativeException::class)
    external fun signMessageByTapSigner(
        isoDep: IsoDep,
        cvc: String,
        message: String,
        path: String,
        masterSignerId: String,
    ): SignedMessage?

    @Throws(NCNativeException::class)
    external fun signMessageBySoftwareKey(
        message: String,
        path: String,
        masterSignerId: String,
    ): SignedMessage?

    @Throws(NCNativeException::class)
    external fun getHealthCheckPath(): String?

    @Throws(NCNativeException::class)
    external fun getRawTransaction(walletId: String, txId: String): String?

    @Throws(NCNativeException::class)
    external fun importDummyTx(dummyTransactionJson: String): Transaction?

    @Throws(NCNativeException::class)
    external fun deleteDummyTx(walletId: String, txId: String): Boolean

    @Throws(NCNativeException::class)
    external fun saveDummyTxRequestToken(
        walletId: String,
        txId: String,
        requestToken: String,
    ): Map<String, Boolean>

    @Throws(NCNativeException::class)
    external fun getDummyTxRequestToken(
        walletId: String,
        txId: String,
    ): Map<String, Boolean>

    @Throws(NCNativeException::class)
    external fun getDummyTransactions(
        walletId: String,
    ): List<Transaction>

    @Throws(NCNativeException::class)
    external fun getDummyTransaction(
        walletId: String,
        txId: String,
    ): Transaction?

    @Throws
    external fun getCurrentSignerIndex(
        xfp: String,
        walletType: Int,
        addressType: Int,
    ): Int

    @Throws
    external fun getSignerByIndex(
        xfp: String,
        walletType: Int,
        addressType: Int,
        index: Int,
    ): SingleSigner?

    external fun getAddressByIndex(
        wallet: WalletBridge,
        from: Int,
        to: Int,
    ): List<String>

    @Throws(NCNativeException::class)
    external fun getIndexFromPath(path: String): Int

    @Throws(NCNativeException::class)
    external fun getAddressPath(walletId: String, address: String): String

    @Throws(NCNativeException::class)
    external fun getAddressPathBySigner(walletId: String, address: String, signer: SingleSigner): String

    @Throws(NCNativeException::class)
    external fun getCoinsFromTxInputs(
        walletId: String,
        inputs: List<TxInput>,
    ): List<UnspentOutput>

    @Throws(NCNativeException::class)
    external fun replaceTransactionId(
        walletId: String,
        txId: String,
        replaceTxId: String,
    )

    @Throws(NCNativeException::class)
    external fun createHotWallet(): Wallet?

    @Throws(NCNativeException::class)
    external fun getMnemonicFromUnbackedUpWallet(walletId: String): String

    @Throws(NCNativeException::class)
    external fun markHotWalletExported(walletId: String)

    @Throws(NCNativeException::class)
    external fun recoverHotWallet(
        mnemonic: String,
        replace: Boolean,
    ): Wallet?

    @Throws(NCNativeException::class)
    external fun exportBBQRWallet(wallet: WalletBridge, density: Int): List<String>

    @Throws(NCNativeException::class)
    external fun exportBBQRTransaction(psbt: String, density: Int): List<String>

    @Throws(NCNativeException::class)
    external fun createSoftwareSignerFromMasterXprv(
        name: String,
        xprv: String,
        isPrimary: Boolean,
        replace: Boolean,
        primaryDecoyPin: String,
    ): MasterSigner?

    @Throws(NCNativeException::class)
    external fun isValidXPrv(xprv: String): Boolean

    @Throws(NCNativeException::class)
    external fun isDefaultBip32Path(
        path: String,
        addressType: Int,
        walletType: Int
    ): Boolean

    @Throws(NCNativeException::class)
    external fun getBip32Path(
        walletType: Int,
        addressType: Int,
        index: Int
    ): String

    @Throws(NCNativeException::class)
    external fun trezorGetPublicKey(
        walletType: Int,
        addressType: Int,
        index: Int,
    ): String

    @Throws(NCNativeException::class)
    external fun trezorParsePublicKeyResponse(
        response: String,
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun trezorSignTransaction(
        wallet: WalletBridge,
        psbt: String,
        xfp: String,
    ): String

    @Throws(NCNativeException::class)
    external fun trezorParseSignTransactionResponse(
        wallet: WalletBridge,
        psbt: String,
        xfp: String,
        response: String,
    ): String

    @Throws(NCNativeException::class)
    external fun trezorSignMessage(
        signer: SingleSigner,
        message: String,
    ): String

    @Throws(NCNativeException::class)
    external fun trezorGetSignMessagePath(
        signer: SingleSigner,
    ): String

    @Throws(NCNativeException::class)
    external fun trezorParseSignMessageResponse(
        response: String,
        message: String,
    ): SignedMessage

    /**
     * Builds the signed-message result for a signature produced outside the SDK (e.g. by a
     * Ledger over BLE/USB): derives [signer]'s address and exports the RFC2440 block.
     */
    @Throws(NCNativeException::class)
    external fun getSignedMessage(
        signer: SingleSigner,
        message: String,
        signature: String,
    ): SignedMessage

    @Throws(NCNativeException::class)
    external fun trezorGetAddress(
        wallet: WalletBridge,
        address: String,
        path: String,
    ): String

    @Throws(NCNativeException::class)
    external fun trezorParseGetAddressResponse(
        response: String,
    ): String

    // region Ledger
    // Stateful step-machine bindings. `transport` is a LedgerTransport ordinal;
    // `sessionId` is a stable per-device id reused across every call while the
    // device stays connected. Each command returns a LedgerStep the caller pumps
    // through onData()/resume() until COMPLETE or FAILED, then reads via
    // ledgerResultString().
    @Throws(NCNativeException::class)
    external fun ledgerGetMasterFingerprint(
        sessionId: String,
        transport: Int,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerGetExtendedPublicKey(
        sessionId: String,
        transport: Int,
        walletType: Int,
        addressType: Int,
        index: Int,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerSignMessage(
        sessionId: String,
        transport: Int,
        derivationPath: String,
        message: String,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerRegisterWallet(
        sessionId: String,
        transport: Int,
        wallet: WalletBridge,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerSignPsbt(
        sessionId: String,
        transport: Int,
        wallet: WalletBridge,
        hmac: String,
        psbt: String,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerGetWalletAddress(
        sessionId: String,
        transport: Int,
        wallet: WalletBridge,
        hmac: String,
        addressIndex: Int,
        change: Boolean,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerOnData(
        sessionId: String,
        data: ByteArray,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerResume(
        sessionId: String,
    ): LedgerStep

    @Throws(NCNativeException::class)
    external fun ledgerResultString(
        sessionId: String,
    ): String

    @Throws(NCNativeException::class)
    external fun getLedgerWalletHmac(
        walletId: String,
    ): String

    @Throws(NCNativeException::class)
    external fun setLedgerWalletHmac(
        walletId: String,
        hmac: String,
    ): Boolean
    // endregion Ledger

    // region BitBox
    // Stateful step-machine bindings, same shape as the Ledger block above: `sessionId`
    // is a stable per-device id (BLE address / USB device name) and every command
    // returns a BitBoxStep the caller pumps through bitboxOnData()/bitboxResume() until
    // COMPLETE, FAILED or REBOOT, then reads with one of the result getters.
    //
    // Unlike Ledger, `transport` is supplied only to bitboxInitialize: that call creates
    // a fresh session (replacing any existing one under the same id), and every other
    // command runs against that session. A transport disconnect invalidates the Noise
    // session, so reconnecting means calling bitboxInitialize again — never bitboxResume.
    @Throws(NCNativeException::class)
    external fun bitboxInitialize(
        sessionId: String,
        transport: Int,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxOnData(
        sessionId: String,
        data: ByteArray,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxResume(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxConfirmPairing(
        sessionId: String,
        accepted: Boolean,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxGetMasterFingerprint(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxGetExtendedPublicKey(
        sessionId: String,
        derivationPath: String,
        checkOnDevice: Boolean,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxIsWalletRegistered(
        sessionId: String,
        wallet: WalletBridge,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxRegisterWallet(
        sessionId: String,
        wallet: WalletBridge,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxSignPsbt(
        sessionId: String,
        wallet: WalletBridge,
        psbt: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxSignMessage(
        sessionId: String,
        derivationPath: String,
        message: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxGetWalletAddress(
        sessionId: String,
        wallet: WalletBridge,
        addressIndex: Int,
        change: Boolean,
        checkOnDevice: Boolean,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxSetDeviceName(
        sessionId: String,
        name: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxCreateNewSeed(
        sessionId: String,
        mnemonicLength: Int,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxShowMnemonic(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxRestoreFromMnemonic(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxCheckSdCard(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxInsertSdCard(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxListBackups(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxRestoreBackup(
        sessionId: String,
        backupId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxChangePassword(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxSetMnemonicPassphraseEnabled(
        sessionId: String,
        enabled: Boolean,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxCreateBackup(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxCheckBackup(
        sessionId: String,
        silent: Boolean,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxFactoryReset(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxInspectFirmware(
        signedFirmware: ByteArray,
    ): BitBoxFirmwareInfo?

    @Throws(NCNativeException::class)
    external fun bitboxEnterFirmwareUpgrade(
        sessionId: String,
        signedFirmware: ByteArray,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxUpgradeFirmware(
        sessionId: String,
        product: Int,
        signedFirmware: ByteArray,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxBootloaderOnData(
        sessionId: String,
        data: ByteArray,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxBootloaderReboot(
        sessionId: String,
    ): BitBoxStep

    @Throws(NCNativeException::class)
    external fun bitboxResultString(
        sessionId: String,
    ): String

    @Throws(NCNativeException::class)
    external fun bitboxResultBoolean(
        sessionId: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun bitboxInitializeResult(
        sessionId: String,
    ): BitBoxInitializeResult?

    @Throws(NCNativeException::class)
    external fun bitboxListBackupsResult(
        sessionId: String,
    ): List<BitBoxBackup>

    @Throws(NCNativeException::class)
    external fun bitboxDeviceInfo(
        sessionId: String,
    ): BitBoxDeviceInfo

    @Throws(NCNativeException::class)
    external fun getBitBoxSignMessagePath(
        signer: SingleSigner,
    ): String

    @Throws(NCNativeException::class)
    external fun getBitBoxSignMessageAddress(
        signer: SingleSigner,
    ): String
    // endregion BitBox

    @Throws(NCNativeException::class)
    external fun parseSignerString(
        signerString: String,
    ): SingleSigner?

    @Throws(NCNativeException::class)
    external fun estimateRollOverTransactionCount(
        walletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>
    ): Int

    @Throws(NCNativeException::class)
    external fun estimateRollOverAmount(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null
    ): PairAmount

    @Throws(NCNativeException::class)
    external fun draftRollOverTransactions(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null
    ): Array<DraftRollOverTransaction>

    @Throws(NCNativeException::class)
    external fun createRollOverTransactions(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount,
        antiFeeSniping: Boolean,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null
    ): List<Transaction>

    @Throws(NCNativeException::class)
    external fun estimateRollOver11TransactionCount(
        walletId: String,
    ): Int

    @Throws(NCNativeException::class)
    external fun estimateRollOver11Amount(
        walletId: String,
        newWalletId: String,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): PairAmount

    @Throws(NCNativeException::class)
    external fun draftRollOver11Transactions(
        walletId: String,
        newWalletId: String,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): List<Transaction>

    @Throws(NCNativeException::class)
    external fun createRollOver11Transactions(
        walletId: String,
        newWalletId: String,
        feeRate: Amount,
        antiFeeSniping: Boolean = false,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): List<Transaction>

    @Throws(NCNativeException::class)
    external fun estimateRollOverFeeForSigningPaths(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount
    ): List<Pair<SigningPath, Amount>>

    @Throws(NCNativeException::class)
    external fun estimateRollOver11FeeForSigningPaths(
        walletId: String,
        newWalletId: String,
        feeRate: Amount
    ): List<Pair<SigningPath, Amount>>

    @Throws(NCNativeException::class)
    external fun getReusedAddresses(
        walletId: String,
        includeEmpty: Boolean,
    ): List<ReusedAddress>

    @Throws(NCNativeException::class)
    external fun estimateConsolidateFeeForSigningPaths(
        walletId: String,
        feeRate: Amount,
        separateAddress: Boolean,
    ): List<Pair<SigningPath, Amount>>

    @Throws(NCNativeException::class)
    external fun draftConsolidateTransactions(
        walletId: String,
        feeRate: Amount,
        separateAddress: Boolean,
        useScriptPath: Boolean,
        signingPath: SigningPath?,
    ): List<Transaction>

    @Throws(NCNativeException::class)
    external fun createConsolidateTransactions(
        walletId: String,
        feeRate: Amount,
        separateAddress: Boolean,
        useScriptPath: Boolean,
        signingPath: SigningPath?,
    ): List<Transaction>

    @Throws(NCNativeException::class)
    external fun exportWalletToPortal(
        walletId: String,
    ): BSMSData?

    @Throws(NCNativeException::class)
    external fun getAddressIndex(
        walletId: String,
        address: String,
    ): Int

    @Throws(NCNativeException::class)
    external fun createNewDecoyPin(
        storagePath: String,
        pin: String,
    )

    @Throws(NCNativeException::class)
    external fun changeDecoyPin(
        storagePath: String,
        oldPin: String,
        newPin: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun decoyPinExists(
        storagePath: String,
        pin: String
    ): Boolean

    @Throws(NCNativeException::class)
    external fun migrateGuestToAccount(
        storagePath: String,
        account: String,
        passphrase: String,
        keep: Boolean,
    )

    /** [wallets, master signers] in Guest storage, across all chains. */
    @Throws(NCNativeException::class)
    external fun getGuestWalletSignerCount(
        storagePath: String,
        passphrase: String,
    ): IntArray

    @Throws(NCNativeException::class)
    external fun markAddressAsUsed(
        walletId: String,
        address: String
    ): Boolean

    @Throws(NCNativeException::class)
    external fun cloneWallet(
        walletId: String,
        decoyPin: String,
    ): Wallet

    @Throws(NCNativeException::class)
    external fun getGlobalGroupWalletConfig(addressType: Int): GlobalGroupWalletConfig

    @Throws(NCNativeException::class)
    external fun updateGroupSandbox(
        groupId: String,
        name: String,
        m: Int,
        n: Int,
        addressType: Int
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun updateGroupSandboxWithScript(
        groupId: String,
        name: String,
        scriptTmpl: String,
        addressType: Int,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun recoverFreeGroupWallet(walletId: String)

    @Throws(NCNativeException::class)
    external fun checkGroupWalletExists(walletId: String): Boolean

    @Throws(NCNativeException::class)
    external fun addSignerToGroup(
        groupId: String,
        signer: SingleSigner,
        index: Int
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun addSignerToGroupWithName(
        groupId: String,
        signer: SingleSigner,
        name: String
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun removeSignerFromGroup(
        groupId: String,
        index: Int
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun removeSignerFromGroupWithName(
        groupId: String,
        name: String
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun finalizeGroup(
        groupId: String,
        keySetIndexes: Set<Int>
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun getGroupWallets(): List<Wallet>

    @Throws(NCNativeException::class)
    external fun getGroups(): List<GroupSandbox>

    @Throws(NCNativeException::class)
    external fun enableGroupWallet(
        osName: String,
        osVersion: String,
        appVersion: String,
        deviceClass: String,
        deviceId: String,
        accessToken: String
    )

    @Throws(NCNativeException::class)
    external fun joinGroupWallet(
        sandboxUrl: String,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun sendGroupWalletMessage(
        walletId: String,
        message: String,
        singleSigner: SingleSigner?
    )

    @Throws(NCNativeException::class)
    external fun getGroupWalletMessages(
        walletId: String,
        page: Int,
        pageSize: Int
    ): List<FreeGroupMessage>

    @Throws(NCNativeException::class)
    external fun updateGroupWalletConfig(
        walletId: String,
        chatRetentionDays: Int,
    )

    @Throws(NCNativeException::class)
    external fun getGroupWalletConfig(
        walletId: String,
    ): FreeGroupWalletConfig

    @Throws(NCNativeException::class)
    external fun getGroupSandbox(
        groupId: String,
    ): GroupSandbox?

    @Throws(NCNativeException::class)
    external fun createGroupSandbox(
        name: String,
        m: Int,
        n: Int,
        addressType: Int,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun createGroupSandboxWithScript(
        name: String,
        scriptTmpl: String,
        addressType: Int,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun getWalletDescriptor(
        walletId: String,
        descriptorPath: Int,
    ): String

    @Throws(NCNativeException::class)
    external fun deleteGroupSandbox(
        groupId: String,
    ): Boolean

    @Throws(NCNativeException::class)
    external fun getGroupOnline(
        groupId: String,
    ): Int

    @Throws(NCNativeException::class)
    external fun getGroupDeviceUID(): String

    @Throws(NCNativeException::class)
    external fun getGroupWalletUnreadMessagesCount(
        walletId: String,
    ): Int

    @Throws(NCNativeException::class)
    external fun setGroupWalletLastReadMessage(
        walletId: String,
        messageId: String,
    )

    @Throws(NCNativeException::class)
    external fun joinGroupWalletById(
        groupId: String,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun setSlotOccupied(
        groupId: String,
        index: Int,
        value: Boolean
    ): GroupSandbox?

    @Throws(NCNativeException::class)
    external fun setSlotOccupiedWithName(
        groupId: String,
        name: String,
        value: Boolean
    ): GroupSandbox?

    @Throws(NCNativeException::class)
    external fun getSignerFromTapsignerMasterSignerByPath(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
        path: String
    ): SingleSigner

    @Throws(NCNativeException::class)
    external fun createReplaceGroup(walletId: String): GroupSandbox

    @Throws(NCNativeException::class)
    external fun acceptReplaceGroup(walletId: String, groupId: String): GroupSandbox

    @Throws(NCNativeException::class)
    external fun declineReplaceGroup(walletId: String, groupId: String)

    @Throws(NCNativeException::class)
    external fun getReplaceGroups(walletId: String): Map<String, Boolean>

    @Throws(NCNativeException::class)
    external fun decryptGroupWalletId(walletId: String): String

    @Throws(NCNativeException::class)
    external fun decryptGroupTxId(walletId: String, txId: String): String

    @Throws(NCNativeException::class)
    external fun getDeprecatedGroupWallets(): List<String>

    @Throws(NCNativeException::class)
    external fun previewGroupPlatformKeyPolicyUpdate(
        walletId: String,
        policies: GroupPlatformKeyPolicies,
    ): GroupPlatformKeyPolicyUpdateRequirement

    @Throws(NCNativeException::class)
    external fun requestGroupPlatformKeyPolicyUpdate(
        walletId: String,
        policies: GroupPlatformKeyPolicies,
    ): GroupPlatformKeyPolicyUpdateRequirement

    @Throws(NCNativeException::class)
    external fun getGroupDummyTransactions(walletId: String): List<GroupDummyTransaction>

    @Throws(NCNativeException::class)
    external fun getGroupDummyTransaction(
        walletId: String,
        dummyTransactionId: String,
    ): GroupDummyTransaction

    @Throws(NCNativeException::class)
    external fun signGroupDummyTransaction(
        walletId: String,
        dummyTransactionId: String,
        signatures: List<String>,
    ): GroupDummyTransaction

    @Throws(NCNativeException::class)
    external fun cancelGroupDummyTransaction(
        walletId: String,
        dummyTransactionId: String,
    )

    @Throws(NCNativeException::class)
    external fun importGroupDummyTx(dummyTransaction: GroupDummyTransaction): Transaction?

    @Throws(NCNativeException::class)
    external fun getGroupTransactionState(walletId: String, txId: String): GroupTransactionState

    @Throws(NCNativeException::class)
    external fun getGroupWalletAlertCount(walletId: String): Int

    @Throws(NCNativeException::class)
    external fun getGroupWalletAlerts(
        walletId: String,
        page: Int,
        pageSize: Int,
    ): List<GroupWalletAlert>

    @Throws(NCNativeException::class)
    external fun markGroupWalletAlertViewed(
        walletId: String,
        alertId: String,
    )

    @Throws(NCNativeException::class)
    external fun dismissGroupWalletAlert(
        walletId: String,
        alertId: String,
    )

    @Throws(NCNativeException::class)
    external fun enableGroupPlatformKey(
        groupId: String,
        names: List<String>,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun disableGroupPlatformKey(
        groupId: String,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun setGroupPlatformKeyPolicies(
        groupId: String,
        policies: GroupPlatformKeyPolicies,
    ): GroupSandbox

    @Throws(NCNativeException::class)
    external fun getMnemonicFromUnbackedUpKey(signerId: String): String

    @Throws(NCNativeException::class)
    external fun createMiniscriptTemplateBySelection(
        multisignType: Int,
        m: Int,
        n: Int,
        newM: Int,
        newN: Int,
        timelockType: Int,
        timeUnit: Int,
        time: Long,
        addressType: Int,
        reuseSigner: Boolean,
    ): String

    @Throws(NCNativeException::class)
    external fun createMiniscriptTemplateByCustom(input: String, addressType: Int): MiniscriptTemplateResult

    @Throws(NCNativeException::class)
    external fun getScriptNodeFromMiniscript(miniscriptTemplate: String): ScriptNodeResult

    @Throws(NCNativeException::class)
    external fun createMiniscriptWallet(
        miniscriptTemplate: String,
        signerMap: Map<String, SingleSigner>,
        name: String,
        description: String,
        addressType: Int,
        allowUsedSigner: Boolean,
        decoyPin: String,
    ): Wallet

    @Throws(NCNativeException::class)
    external fun getCurrentIndexFromMasterSigner(mastersignerId: String, walletType: Int, addressType: Int): Int

    @Throws(NCNativeException::class)
    external fun getTimelockedCoins(
        walletId: String,
        inputs: List<TxInput>
    ): Pair<Long, List<UnspentOutput>>

    @Throws(NCNativeException::class)
    external fun estimateFeeForSigningPaths(
        walletId: String,
        outputs: Map<String, Amount>,
        inputs: List<TxInput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
        replaceTxId: String
    ): List<Pair<SigningPath, Amount>>

    @Throws(NCNativeException::class)
    external fun isPreimageRevealed(walletId: String, txId: String, hash: ByteArray): Boolean

    @Throws(NCNativeException::class)
    external fun revealPreimage(walletId: String, txId: String, hash: ByteArray, preimage: ByteArray): Boolean

    @Throws(NCNativeException::class)
    external fun isSatisfiable(walletId: String, nodeId: IntArray, psbt: String): Boolean

    @Throws(NCNativeException::class)
    external fun getKeySetStatus(walletId: String, nodeId: IntArray, txId: String): KeySetStatus

    @Throws(NCNativeException::class)
    external fun getTimelockedUntil(walletId: String, txId: String): Pair<Long, MiniscriptTimelockBased>

    @Throws(NCNativeException::class)
    external fun clearScriptNodeCache(walletId: String)

    @Throws(NCNativeException::class)
    external fun getCoinsGroupedBySubPolicies(walletId: String, nodeId: IntArray, txId: String): List<CoinsGroup>

    @Throws(NCNativeException::class)
    external fun getSpendableNowAmount(walletId: String): Amount

    @Throws(NCNativeException::class)
    external fun getTransactionSigners(walletId: String, txId: String): List<SingleSigner>

    @Throws(NCNativeException::class)
    external fun getTimelockTemplate(timelockType: Int, timeUnit: Int, time: Long): String

    companion object {
        init {
            System.loadLibrary(LIB_NAME)
        }
    }
}
