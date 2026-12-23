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
import com.nunchuk.android.satochip.SatochipCapabilities
import com.nunchuk.android.satochip.SatochipCard
import com.nunchuk.android.satochip.SatochipProgress
import com.nunchuk.android.model.Amount
import com.nunchuk.android.model.AppSettings
import com.nunchuk.android.model.CoinCollection
import com.nunchuk.android.model.CoinTag
import com.nunchuk.android.model.ColdCardHealth
import com.nunchuk.android.model.Device
import com.nunchuk.android.model.GlobalGroupWalletConfig
import com.nunchuk.android.model.GroupDummyTransaction
import com.nunchuk.android.model.GroupPlatformKeyPolicies
import com.nunchuk.android.model.GroupSandbox
import com.nunchuk.android.model.MasterSigner
import com.nunchuk.android.model.MiniscriptTemplateResult
import com.nunchuk.android.model.NunchukMatrixEvent
import com.nunchuk.android.model.ReusedAddress
import com.nunchuk.android.model.SatsCardSlot
import com.nunchuk.android.model.ScriptNodeResult
import com.nunchuk.android.model.SigningPath
import com.nunchuk.android.model.SingleSigner
import com.nunchuk.android.model.Transaction
import com.nunchuk.android.model.TxInput
import com.nunchuk.android.model.UnspentOutput
import com.nunchuk.android.model.Wallet
import com.nunchuk.android.model.bridge.toBridge
import com.nunchuk.android.type.AddressType
import com.nunchuk.android.type.DescriptorPath
import com.nunchuk.android.type.ExportFormat
import com.nunchuk.android.type.BitBoxMnemonicLength
import com.nunchuk.android.type.BitBoxProduct
import com.nunchuk.android.type.BitBoxTransport
import com.nunchuk.android.type.LedgerTransport
import com.nunchuk.android.type.MiniscriptTimelockBased
import com.nunchuk.android.type.SignerTag
import com.nunchuk.android.type.SignerType
import com.nunchuk.android.type.WalletType

@Suppress("Unused")
class NunchukNativeSdk {

    private val nunchukAndroid: LibNunchukAndroid = LibNunchukAndroid()

    @Throws(NCNativeException::class)
    fun initNunchuk(
        appSettings: AppSettings,
        passphrase: String,
        accountId: String,
        deviceId: String,
        decoyPin: String,
        baseApiUrl: String,
        internalEncryptKey: ByteArray = ByteArray(0),
        recoveryMode: Boolean = false,
    ) {
        nunchukAndroid.initNunchuk(
            chain = appSettings.chain.ordinal,
            hwiPath = appSettings.hwiPath,
            enableProxy = appSettings.enableProxy,
            proxyHost = appSettings.proxyHost,
            proxyPort = appSettings.proxyPort,
            proxyUsername = appSettings.proxyUsername,
            proxyPassword = appSettings.proxyPassword,
            electrumServers = appSettings.electrumServers,
            liquidServers = appSettings.liquidServers,
            backendType = appSettings.backendType.ordinal,
            storagePath = appSettings.storagePath,
            passphrase = passphrase,
            accountId = accountId,
            deviceId = deviceId,
            decoyPin = decoyPin,
            baseApiUrl = baseApiUrl,
            internalEncryptKey = internalEncryptKey,
            recoveryMode = recoveryMode,
        )
    }

    /**
     * Databases opened after this call erase an internal value (mnemonic / master xprv) that the
     * current internal encrypt key cannot decrypt and read it back as empty, instead of throwing.
     * Erasing is permanent: only turn this on once the previous key is known to be gone.
     */
    @Throws(NCNativeException::class)
    fun recoveryMode(value: Boolean) = nunchukAndroid.recoveryMode(value)

    @Throws(NCNativeException::class)
    fun createSigner(
        name: String,
        xpub: String,
        publicKey: String,
        derivationPath: String,
        masterFingerprint: String,
        type: SignerType,
        tags: List<SignerTag>,
        replace: Boolean
    ) = nunchukAndroid.createSigner(
        name = name,
        xpub = xpub,
        publicKey = publicKey,
        derivationPath = derivationPath,
        masterFingerprint = masterFingerprint,
        type = type,
        tags = tags,
        replace = replace,
    )

    @Throws(NCNativeException::class)
    fun createKeystoneSigner(
        qrData: String,
    ) = nunchukAndroid.parseKeystoneSigner(
        qrData = qrData
    )

    @Throws(NCNativeException::class)
    fun parsePassportSigners(
        qrData: List<String>,
    ) = nunchukAndroid.parsePassportSigners(qrData)

    /**
     * Resolves a Jade PIN-unlock QR by calling the Blockstream PIN server; returns the payload
     * to hand back to the device via [exportJadePinQR]. Performs network I/O.
     */
    @Throws(NCNativeException::class)
    fun handleJadePinQR(
        qrData: List<String>,
    ) = nunchukAndroid.handleJadePinQR(qrData)

    /** Encodes the PIN server response as BC-UR fragments for Jade to scan. */
    @Throws(NCNativeException::class)
    fun exportJadePinQR(
        pin: String,
        fragmentLen: Int = 200,
    ) = nunchukAndroid.exportJadePinQR(pin, fragmentLen)

    @Throws(NCNativeException::class)
    fun createSoftwareSigner(
        name: String,
        mnemonic: String,
        passphrase: String,
        isPrimary: Boolean,
        replace: Boolean,
        primaryDecoyPin: String
    ) = nunchukAndroid.createSoftwareSigner(
        name = name,
        mnemonic = mnemonic,
        passphrase = passphrase,
        isPrimary = isPrimary,
        replace = replace,
        primaryDecoyPin = primaryDecoyPin
    )

    @Throws(NCNativeException::class)
    fun getRemoteSigner(masterFingerprint: String, derivationPath: String) =
        nunchukAndroid.getRemoteSigners()
            .first { it.masterFingerprint == masterFingerprint && it.derivationPath == derivationPath }

    @Throws(NCNativeException::class)
    fun getRemoteSigners() = nunchukAndroid.getRemoteSigners()

    @Throws(NCNativeException::class)
    fun updateRemoteSigner(signer: SingleSigner) {
        nunchukAndroid.updateRemoteSigner(signer)
    }

    @Throws(NCNativeException::class)
    fun deleteRemoteSigner(masterFingerprint: String, derivationPath: String) {
        nunchukAndroid.deleteRemoteSigner(
            masterFingerprint = masterFingerprint,
            derivationPath = derivationPath
        )
    }

    @Throws(NCNativeException::class)
    fun createWallet(
        name: String,
        totalRequireSigns: Int,
        signers: List<SingleSigner>,
        addressType: AddressType,
        isEscrow: Boolean,
        description: String,
        decoyPin: String = "",
        disableValueKeyset: Boolean = false,
    ) = nunchukAndroid.createWallet(
        name = name,
        totalRequireSigns = totalRequireSigns,
        signers = signers,
        addressType = addressType.ordinal,
        isEscrow = isEscrow,
        description = description,
        decoyPin = decoyPin,
        disableValueKeyset = disableValueKeyset
    )

    @Throws(NCNativeException::class)
    fun draftWallet(
        name: String,
        totalRequireSigns: Int,
        signers: List<SingleSigner>,
        addressType: AddressType,
        isEscrow: Boolean,
        description: String,
    ) = nunchukAndroid.draftWallet(
        name = name,
        totalRequireSigns = totalRequireSigns,
        signers = signers,
        addressType = addressType.ordinal,
        isEscrow = isEscrow,
        description = description
    )

    @Throws(NCNativeException::class)
    fun getWallets() = nunchukAndroid.getWallets()

    @Throws(NCNativeException::class)
    fun getMostRecentlyUsedWallets() = nunchukAndroid.getMostRecentlyUsedWallets()

    @Throws(NCNativeException::class)
    fun exportWallet(walletId: String, filePath: String, format: ExportFormat) =
        nunchukAndroid.exportWallet(
            walletId = walletId,
            filePath = filePath,
            format = format.ordinal
        )

    @Throws(NCNativeException::class)
    fun exportKeystoneWallet(walletId: String, density: Int) = nunchukAndroid.exportKeystoneWallet(
        walletId = walletId,
        density = density
    )

    @Throws(NCNativeException::class)
    fun exportBCR2020010Wallet(walletId: String, density: Int) =
        nunchukAndroid.exportBCR2020010Wallet(
            walletId = walletId,
            density = density
        )

    @Throws(NCNativeException::class)
    fun getWallet(walletId: String) = nunchukAndroid.getWallet(walletId)

    @Throws(NCNativeException::class)
    fun updateWallet(wallet: Wallet) = nunchukAndroid.updateWallet(wallet.toBridge())

    @Throws(NCNativeException::class)
    fun importKeystoneWallet(
        qrData: List<String>,
        description: String,
    ) = nunchukAndroid.importKeystoneWallet(
        qrData = qrData,
        description = description
    )

    @Throws(NCNativeException::class)
    fun generateMnemonic(count: Int = 24) = nunchukAndroid.generateMnemonic(count)

    //https://iancoleman.io/bip39/
    @Throws(NCNativeException::class)
    fun getBip39WordList() = nunchukAndroid.getBip39WordList()

    @Throws(NCNativeException::class)
    fun checkMnemonic(mnemonic: String) = nunchukAndroid.checkMnemonic(mnemonic)

    @Throws(NCNativeException::class)
    fun getMasterSigner(masterSignerId: String) = nunchukAndroid.getMasterSigner(masterSignerId)

    @Throws(NCNativeException::class)
    fun getMasterSigners() = nunchukAndroid.getMasterSigners()

    @Throws(NCNativeException::class)
    fun deleteMasterSigner(masterSignerId: String) =
        nunchukAndroid.deleteMasterSigner(masterSignerId)

    @Throws(NCNativeException::class)
    fun getSignersFromMasterSigner(masterSignerId: String) =
        nunchukAndroid.getSignersFromMasterSigner(masterSignerId)

    @Throws(NCNativeException::class)
    fun updateMasterSigner(masterSigner: MasterSigner) =
        nunchukAndroid.updateMasterSigner(masterSigner)

    @Throws(NCNativeException::class)
    fun getUnusedSignerFromMasterSigner(
        masterSignerId: String,
        walletType: WalletType,
        addressType: AddressType,
    ) = nunchukAndroid.getUnusedSignerFromMasterSigner(
        masterSignerId = masterSignerId,
        walletType = walletType.ordinal,
        addressType = addressType.ordinal
    )

    @Throws(NCNativeException::class)
    fun broadcastTransaction(walletId: String, txId: String) = nunchukAndroid.broadcastTransaction(
        walletId = walletId,
        txId = txId
    )

    @Throws(NCNativeException::class)
    fun createTransaction(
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
    ) = nunchukAndroid.createTransaction(
        walletId = walletId,
        outputs = outputs,
        memo = memo,
        inputs = inputs,
        feeRate = feeRate,
        subtractFeeFromAmount = subtractFeeFromAmount,
        replaceTxId = replaceTxId,
        antiFeeSniping = antiFeeSniping,
        useScriptPath = useScriptPath,
        signingPath = signingPath
    )

    @Throws(NCNativeException::class)
    fun createInheritanceClaimTransaction(
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        isDraft: Boolean,
        bsms: String? = null,
        subtractFeeFromAmount: Boolean = true,
    ) = nunchukAndroid.createInheritanceClaimTransaction(
        signers = signers,
        psbt = psbt,
        subAmount = subAmount,
        feeRate = feeRate,
        fee = fee,
        isDraft = isDraft,
        bsms = bsms,
        subtractFeeFromAmount = subtractFeeFromAmount
    )

    @Throws(NCNativeException::class)
    fun decodeTx(
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        subtractFeeFromAmount: Boolean = true,
    ) = nunchukAndroid.decodeTx(
        signers = signers,
        psbt = psbt,
        subAmount = subAmount,
        feeRate = feeRate,
        fee = fee,
        subtractFeeFromAmount = subtractFeeFromAmount
    )

    @Throws(NCNativeException::class)
    fun signSoftwarePsbt(
        masterSignerId: String,
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        subtractFeeFromAmount: Boolean = true,
    ) = nunchukAndroid.signSoftwarePsbt(
        masterSignerId = masterSignerId,
        signers = signers,
        psbt = psbt,
        subAmount = subAmount,
        feeRate = feeRate,
        fee = fee,
        subtractFeeFromAmount = subtractFeeFromAmount
    )

    @Throws(NCNativeException::class)
    fun signTapSignerPsbt(
        isoDep: IsoDep,
        cvc: String,
        signers: List<SingleSigner>,
        psbt: String,
        subAmount: String,
        feeRate: String,
        fee: String,
        subtractFeeFromAmount: Boolean = true,
    ) = nunchukAndroid.signTapSignerPsbt(
        isoDep = isoDep,
        cvc = cvc,
        signers = signers,
        psbt = psbt,
        subAmount = subAmount,
        feeRate = feeRate,
        fee = fee,
        subtractFeeFromAmount = subtractFeeFromAmount
    )

    @Throws(NCNativeException::class)
    fun draftTransaction(
        walletId: String,
        outputs: Map<String, Amount>,
        inputs: List<TxInput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
        replaceTxId: String,
        useScriptPath: Boolean,
        signingPath: SigningPath? = null
    ) = nunchukAndroid.draftTransaction(
        walletId = walletId,
        outputs = outputs,
        inputs = inputs,
        feeRate = feeRate,
        subtractFeeFromAmount = subtractFeeFromAmount,
        replaceTxId = replaceTxId,
        useScriptPath = useScriptPath,
        signingPath = signingPath
    )

    @Throws(NCNativeException::class)
    fun draftRbfTransaction(
        walletId: String,
        feeRate: Amount,
        replaceTxId: String,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): Transaction = nunchukAndroid.draftRbfTransaction(
        walletId = walletId,
        feeRate = feeRate,
        replaceTxId = replaceTxId,
        useScriptPath = useScriptPath,
        signingPath = signingPath,
    )

    @Throws(NCNativeException::class)
    fun deleteTransaction(walletId: String, txId: String) = nunchukAndroid.deleteTransaction(
        walletId = walletId,
        txId = txId
    )

    @Throws(NCNativeException::class)
    fun exportKeystoneTransaction(walletId: String, txId: String, density: Int) =
        nunchukAndroid.exportKeystoneTransaction(
            walletId = walletId,
            txId = txId,
            density = density
        )

    @Throws(NCNativeException::class)
    fun exportTransaction(
        walletId: String,
        txId: String,
        filePath: String,
    ) = nunchukAndroid.exportTransaction(
        walletId = walletId,
        txId = txId,
        filePath = filePath
    )

    @Throws(NCNativeException::class)
    fun getTransaction(walletId: String, txId: String) = nunchukAndroid.getTransaction(
        walletId = walletId,
        txId = txId
    )

    @Throws(NCNativeException::class)
    fun replaceTransaction(
        walletId: String,
        txId: String,
        newFeeRate: Amount,
        antiFeeSniping: Boolean,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ) = nunchukAndroid.replaceTransaction(
        walletId = walletId,
        txId = txId,
        newFeeRate = newFeeRate,
        antiFeeSniping = antiFeeSniping,
        useScriptPath = useScriptPath,
        signingPath = signingPath
    )

    @Throws(NCNativeException::class)
    fun importTransaction(walletId: String, filePath: String) = nunchukAndroid.importTransaction(
        walletId = walletId,
        filePath = filePath
    )

    @Throws(NCNativeException::class)
    fun getTransactionHistory(walletId: String, count: Int, skip: Int) =
        nunchukAndroid.getTransactionHistory(
            walletId = walletId,
            count = count,
            skip = skip
        )

    @Throws(NCNativeException::class)
    fun importKeystoneTransaction(walletId: String, qrData: List<String>) =
        nunchukAndroid.importKeystoneTransaction(
            walletId = walletId,
            qrData = qrData
        )

    @Throws(NCNativeException::class)
    fun updateTransactionMemo(
        walletId: String,
        txId: String,
        newMemo: String,
    ) = nunchukAndroid.updateTransactionMemo(
        walletId = walletId,
        txId = txId,
        newMemo = newMemo
    )

    @Throws(NCNativeException::class)
    fun updateTransaction(
        walletId: String,
        txId: String,
        newTxId: String,
        rawTx: String,
        rejectMsg: String,
    ) = nunchukAndroid.updateTransaction(
        walletId = walletId,
        txId = txId,
        newTxId = newTxId,
        rawTx = rawTx,
        rejectMsg = rejectMsg
    )

    @Throws(NCNativeException::class)
    fun signTransaction(
        walletId: String,
        txId: String,
        device: Device,
    ) = nunchukAndroid.signTransaction(
        walletId = walletId,
        txId = txId,
        device = device
    )

    @Throws(NCNativeException::class)
    fun signAirgapTransaction(initEventId: String, masterSignerId: String) =
        nunchukAndroid.signAirgapTransaction(initEventId, masterSignerId)

    @Throws(NCNativeException::class)
    fun exportTransactionHistory(
        walletId: String,
        filePath: String,
        format: ExportFormat,
    ) = nunchukAndroid.exportTransactionHistory(
        walletId = walletId,
        filePath = filePath,
        format = format.ordinal
    )

    @Throws(NCNativeException::class)
    fun getAddresses(
        walletId: String,
        used: Boolean,
        internal: Boolean,
    ) = nunchukAndroid.getAddresses(
        walletId = walletId,
        used = used,
        internal = internal
    )

    @Throws(NCNativeException::class)
    fun getAddressBalance(walletId: String, address: String) = nunchukAndroid.getAddressBalance(
        walletId = walletId,
        address = address
    )

    @Throws(NCNativeException::class)
    fun getUnspentOutputs(walletId: String) = nunchukAndroid.getUnspentOutputs(
        walletId = walletId
    )

    @Throws(NCNativeException::class)
    fun newAddress(walletId: String, internal: Boolean = false) = nunchukAndroid.newAddress(
        walletId = walletId,
        internal = internal
    )

    @Throws(NCNativeException::class)
    fun valueFromAmount(amount: Amount) = nunchukAndroid.valueFromAmount(amount = amount)

    @Throws(NCNativeException::class)
    fun estimateFee(type: Int) = nunchukAndroid.estimateFee(type = type)

    @Throws(NCNativeException::class)
    fun isValidAddress(address: String) = nunchukAndroid.isValidAddress(address = address)

    @Throws(NCNativeException::class)
    fun isSilentPaymentAddress(address: String) = nunchukAndroid.isSilentPaymentAddress(address = address)

    @Throws(NCNativeException::class)
    fun isLiquidAddress(address: String) = nunchukAndroid.isLiquidAddress(address = address)

    @Throws(NCNativeException::class)
    fun getDevices() = nunchukAndroid.getDevices()

    @Throws(NCNativeException::class)
    fun getChainTip(liquid: Boolean = false) = nunchukAndroid.getChainTip(liquid)

    @Throws(NCNativeException::class)
    fun sendSignerPassphrase(masterSignerId: String, passphrase: String) =
        nunchukAndroid.sendSignerPassphrase(masterSignerId, passphrase)

    @Throws(NCNativeException::class)
    fun clearSignerPassphrase(masterSignerId: String) =
        nunchukAndroid.clearSignerPassphrase(masterSignerId)

    @Throws(NCNativeException::class)
    fun isValidSignerPassphrase(masterSignerId: String, passphrase: String): Boolean =
        nunchukAndroid.isValidSignerPassphrase(masterSignerId, passphrase)

    @Throws(NCNativeException::class)
    fun getSignerMnemonic(signerId: String, passphrase: String = ""): String =
        nunchukAndroid.getSignerMnemonic(signerId, passphrase)

    @Throws(NCNativeException::class)
    fun getSignerMasterXprv(signerId: String): String =
        nunchukAndroid.getSignerMasterXprv(signerId)

    @Throws(NCNativeException::class)
    fun hasSignerMnemonic(signerId: String): Boolean =
        nunchukAndroid.hasSignerMnemonic(signerId)

    @Throws(NCNativeException::class)
    fun hasSignerMasterXprv(signerId: String): Boolean =
        nunchukAndroid.hasSignerMasterXprv(signerId)

    @Throws(NCNativeException::class)
    fun deleteWallet(walletId: String) = nunchukAndroid.deleteWallet(walletId)

    @Throws(NCNativeException::class)
    fun initSharedWallet(
        roomId: String,
        name: String,
        totalSigns: Int,
        requireSigns: Int,
        addressType: AddressType,
        isEscrow: Boolean,
        des: String,
        signers: List<SingleSigner>,
    ) = nunchukAndroid.initSharedWallet(
        roomId = roomId,
        name = name,
        totalSigns = totalSigns,
        requireSigns = requireSigns,
        addressType = addressType.ordinal,
        isEscrow = isEscrow,
        des = des,
        signers = signers
    )

    @Throws(NCNativeException::class)
    fun joinSharedWallet(roomId: String, signer: SingleSigner) = nunchukAndroid.joinSharedWallet(
        roomId = roomId,
        signer = signer
    )

    @Throws(NCNativeException::class)
    fun leaveSharedWallet(roomId: String, joinEventId: String, reason: String) =
        nunchukAndroid.leaveSharedWallet(
            roomId = roomId,
            joinEventId = joinEventId,
            reason = reason
        )

    @Throws(NCNativeException::class)
    fun cancelSharedWallet(roomId: String, reason: String) = nunchukAndroid.cancelSharedWallet(
        roomId = roomId,
        reason = reason
    )

    @Throws(NCNativeException::class)
    fun createSharedWallet(roomId: String) = nunchukAndroid.createSharedWallet(roomId = roomId)

    @Throws(NCNativeException::class)
    fun consumeEvent(event: NunchukMatrixEvent) {
        nunchukAndroid.consumeEvent(event = event)
    }

    @Throws(NCNativeException::class)
    fun hasRoomWallet(roomId: String) = nunchukAndroid.hasRoomWallet(roomId = roomId)

    @Throws(NCNativeException::class)
    fun getRoomWallet(roomId: String) = nunchukAndroid.getRoomWallet(roomId = roomId)

    @Throws(NCNativeException::class)
    fun getAllRoomWallets() = nunchukAndroid.getAllRoomWallets()

    @Throws(NCNativeException::class)
    fun initRoomTransaction(
        roomId: String,
        outputs: Map<String, Amount>,
        memo: String,
        inputs: List<UnspentOutput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
    ) = nunchukAndroid.initRoomTransaction(
        roomId = roomId,
        outputs = outputs,
        memo = memo,
        inputs = inputs,
        feeRate = feeRate,
        subtractFeeFromAmount = subtractFeeFromAmount
    )

    @Throws(NCNativeException::class)
    fun signRoomTransaction(
        initEventId: String,
        device: Device,
    ) = nunchukAndroid.signRoomTransaction(initEventId, device)

    @Throws(NCNativeException::class)
    fun rejectRoomTransaction(
        initEventId: String,
        reason: String,
    ) = nunchukAndroid.rejectRoomTransaction(initEventId, reason)

    @Throws(NCNativeException::class)
    fun cancelRoomTransaction(
        initEventId: String,
        reason: String,
    ) = nunchukAndroid.cancelRoomTransaction(initEventId, reason)

    @Throws(NCNativeException::class)
    fun broadcastRoomTransaction(
        initEventId: String,
    ) = nunchukAndroid.broadcastRoomTransaction(initEventId)

    @Throws(NCNativeException::class)
    fun getRoomTransaction(
        initEventId: String,
    ) = nunchukAndroid.getRoomTransaction(initEventId)

    @Throws(NCNativeException::class)
    fun getPendingTransactions(
        roomId: String,
    ) = nunchukAndroid.getPendingTransactions(roomId)

    @Throws(NCNativeException::class)
    fun getTransactionId(
        eventId: String,
    ) = nunchukAndroid.getTransactionId(eventId)

    @Throws(NCNativeException::class)
    fun consumeSyncEvent(event: NunchukMatrixEvent) {
        nunchukAndroid.consumeSyncEvent(event = event)
    }

    @Throws(NCNativeException::class)
    fun enableAutoBackUp(
        enable: Boolean,
    ) = nunchukAndroid.enableAutoBackUp(enable)

    @Throws(NCNativeException::class)
    fun registerAutoBackUp(
        syncRoomId: String,
        accessToken: String,
    ) = nunchukAndroid.registerAutoBackUp(syncRoomId, accessToken)

    @Throws(NCNativeException::class)
    fun uploadFileCallback(
        fileJsonInfo: String,
        fileUrl: String,
    ) = nunchukAndroid.uploadFileCallback(fileJsonInfo = fileJsonInfo, fileUrl = fileUrl)

    @Throws(NCNativeException::class)
    fun registerDownloadFileBackup() = nunchukAndroid.registerDownloadFileBackup()

    @Throws(NCNativeException::class)
    fun downloadFileCallback(
        fileJsonInfo: String,
        fileData: ByteArray,
    ) = nunchukAndroid.downloadFileCallback(fileJsonInfo, fileData)

    @Throws(NCNativeException::class)
    fun writeFileCallback(
        fileJsonInfo: String,
        fileData: String,
    ) = nunchukAndroid.writeFileCallback(fileJsonInfo, fileData)

    @Throws(NCNativeException::class)
    fun importWallet(
        filePath: String,
        name: String,
        description: String,
    ) = nunchukAndroid.importWallet(filePath = filePath, name = name, description = description)

    @Throws(NCNativeException::class)
    fun healthCheckMasterSigner(
        fingerprint: String,
        message: String,
        signature: String,
        path: String,
    ) = nunchukAndroid.healthCheckMasterSigner(
        fingerprint = fingerprint,
        message = message,
        signature = signature,
        path = path
    )

    @Throws(NCNativeException::class)
    fun healthCheckSingleSigner(
        signer: SingleSigner,
        message: String,
        signature: String,
    ) = nunchukAndroid.healthCheckSingleSigner(
        signer = signer,
        message = message,
        signature = signature
    )

    @Throws(NCNativeException::class)
    fun sendErrorEvent(
        roomId: String,
        platform: String,
        code: String,
        message: String,
    ) = nunchukAndroid.sendErrorEvent(
        roomId = roomId,
        platform = platform,
        code = code,
        message = message
    )

    @Throws(NCNativeException::class)
    fun backup() = nunchukAndroid.backup()

    @Throws(NCNativeException::class)
    fun tapSignerStatus(
        isoDep: IsoDep,
    ) = nunchukAndroid.tapSignerStatus(isoDep)

    @Throws(NCNativeException::class)
    fun initTapSigner(
        isoDep: IsoDep,
        oldCvc: String,
        chainCode: String,
    ) = nunchukAndroid.initTapSigner(isoDep, oldCvc, chainCode)

    @Throws(NCNativeException::class)
    fun createTapSigner(
        isoDep: IsoDep,
        cvc: String,
        name: String,
        replace: Boolean
    ) = nunchukAndroid.createTapSigner(isoDep, cvc, name, replace)

    @Throws(NCNativeException::class)
    fun signTransactionByTapSigner(
        isoDep: IsoDep,
        cvc: String,
        walletId: String,
        txId: String,
    ) = nunchukAndroid.signTransactionByTapSigner(isoDep, cvc, walletId, txId)

    @Throws(NCNativeException::class)
    fun getBackupTapSignerKey(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
    ) = nunchukAndroid.getBackupTapSignerKey(isoDep, cvc, masterSignerId)

    @Throws(NCNativeException::class)
    fun changeCvcTapSigner(
        isoDep: IsoDep,
        oldCvc: String,
        newCvc: String,
        masterSignerId: String,
    ) = nunchukAndroid.changeCvcTapSigner(isoDep, oldCvc, newCvc, masterSignerId)

    @Throws(NCNativeException::class)
    fun healthCheckTapSigner(
        isoDep: IsoDep,
        cvc: String,
        fingerprint: String,
        message: String,
        signature: String,
        path: String,
    ) = nunchukAndroid.healthCheckTapSigner(isoDep, cvc, fingerprint, message, signature, path)

    @Throws(NCNativeException::class)
    fun waitTapSigner(
        isoDep: IsoDep,
    ) = nunchukAndroid.waitTapSigner(isoDep)

    @Throws(NCNativeException::class)
    fun generateRandomChainCode(): String = nunchukAndroid.generateRandomChainCode()

    @Throws(NCNativeException::class)
    fun tapSignerTopUpXpub(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
    ) = nunchukAndroid.tapSignerTopUpXpub(isoDep, cvc, masterSignerId)

    @Throws(NCNativeException::class)
    fun cacheDefaultTapsignerMasterSignerXPub(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
    ) = nunchukAndroid.cacheDefaultTapsignerMasterSignerXPub(isoDep, cvc, masterSignerId)

    @Throws(NCNativeException::class)
    fun getTapSignerStatusFromMasterSigner(
        masterSignerId: String,
    ) = nunchukAndroid.getTapSignerStatusFromMasterSigner(masterSignerId)

    @Throws(NCNativeException::class)
    fun signRoomTransactionByTapSigner(
        isoDep: IsoDep,
        cvc: String,
        initEventId: String,
    ) = nunchukAndroid.signRoomTransactionByTapSigner(isoDep, cvc, initEventId)

    @Throws(NCNativeException::class)
    fun decryptBackUpKey(
        backUpKey: String,
        decryptionKey: String,
        rawName: String,
    ) = nunchukAndroid.decryptBackUpKey(backUpKey, decryptionKey, rawName)

    @Throws(NCNativeException::class)
    fun parseWalletDescriptor(content: String) = nunchukAndroid.parseWalletDescriptor(content)

    fun parseKeystoneWallet(chain: Int, qrData: List<String>) =
        nunchukAndroid.parseKeystoneWallet(chain, qrData)

    @Throws(NCNativeException::class)
    fun hasSigner(signer: SingleSigner) = nunchukAndroid.hasSigner(signer)

    @Throws(NCNativeException::class)
    fun getSigner(signer: SingleSigner) = nunchukAndroid.getSigner(signer)

    @Throws(NCNativeException::class)
    fun getMatrixEvent(
        eventId: String,
    ) = nunchukAndroid.getMatrixEvent(eventId)

    @Throws(NCNativeException::class)
    fun getSatsCardStatus(
        isoDep: IsoDep,
    ) = nunchukAndroid.getSatsCardStatus(isoDep)

    @Throws(NCNativeException::class)
    fun setupSatsCard(
        isoDep: IsoDep,
        cvc: String,
        chainCode: String,
    ) = nunchukAndroid.setupSatsCard(isoDep, cvc, chainCode)

    @Throws(NCNativeException::class)
    fun loadSatsCardSlotsBalance(
        slots: List<SatsCardSlot>,
    ) = nunchukAndroid.loadSatsCardSlotsBalance(slots)

    @Throws(NCNativeException::class)
    fun unsealSatsCard(
        isoDep: IsoDep,
        cvc: String,
        slot: SatsCardSlot,
    ) = nunchukAndroid.unsealSatsCard(isoDep, cvc, slot)

    @Throws(NCNativeException::class)
    fun sweepBalance(
        slots: List<SatsCardSlot>,
        walletId: String,
        feeRate: Int,
    ) = nunchukAndroid.sweepBalance(slots, walletId, feeRate)

    @Throws(NCNativeException::class)
    fun getSlotKeys(
        isoDep: IsoDep,
        cvc: String,
        slots: List<SatsCardSlot>,
    ) = nunchukAndroid.getSlotKeys(isoDep, cvc, slots)

    @Throws(NCNativeException::class)
    fun getAutoCardStatus(
        isoDep: IsoDep,
    ) = nunchukAndroid.getAutoCardStatus(isoDep)

    @Throws(NCNativeException::class)
    fun draftSatscardTransaction(
        slots: List<SatsCardSlot>,
        address: String,
        feeRate: Int,
    ) = nunchukAndroid.draftSatscardTransaction(slots, address, feeRate)

    @Throws(NCNativeException::class)
    fun waitAutoCard(
        isoDep: IsoDep,
    ) = nunchukAndroid.waitAutoCard(isoDep)

    @Throws(NCNativeException::class)
    fun loadTransaction(
        txId: String,
    ) = nunchukAndroid.loadTransaction(txId)

    @Throws(NCNativeException::class)
    fun getMk4Signers(
        records: Array<NdefRecord>,
    ) = nunchukAndroid.getMk4Signers(records)

    @Throws(NCNativeException::class)
    fun createMk4Signer(
        signer: SingleSigner,
        replaced: Boolean = false,
    ) = nunchukAndroid.createMk4Signer(signer, replaced)

    @Throws(NCNativeException::class)
    fun exportWalletToMk4(
        walletId: String,
    ) = nunchukAndroid.exportWalletToMk4(walletId)

    @Throws(NCNativeException::class)
    fun sendDataToMk4(
        data: String,
    ): Array<NdefRecord> = nunchukAndroid.sendDataToMk4(data)

    @Throws(NCNativeException::class)
    fun exportWalletToBsmsById(
        walletId: String,
    ) = nunchukAndroid.exportWalletToBsmsById(walletId)

    /** Base64 BIP-138 backup of the wallet descriptor. Two exports of a wallet differ (random nonce). */
    @Throws(NCNativeException::class)
    fun exportBip138Wallet(walletId: String) = nunchukAndroid.exportBip138Wallet(walletId)

    /** @param backup Base64 text; encode the raw bytes of a `.bip138` file first. */
    @Throws(NCNativeException::class)
    fun importBip138Wallet(
        backup: String,
        signerId: String,
        name: String,
        description: String = "",
    ) = nunchukAndroid.importBip138Wallet(backup, signerId, name, description)

    /**
     * Tries every signer in storage; the first that opens [backup] saves and returns the wallet.
     *
     * @param backup Base64 text; encode the raw bytes of a `.bip138` file first.
     */
    @Throws(NCNativeException::class)
    fun recoverBip138Wallet(
        backup: String,
        name: String,
        description: String = "",
        progress: Bip138RecoverProgress = Bip138RecoverProgress { _, _ -> true },
    ) = nunchukAndroid.recoverBip138Wallet(backup, name, description, progress)

    @Throws(NCNativeException::class)
    fun exportWalletToQRDescriptor(
        walletId: String,
    ) = nunchukAndroid.exportWalletToQRDescriptor(walletId)

    @Throws(NCNativeException::class)
    fun exportWalletToBsms(
        wallet: Wallet,
    ) = nunchukAndroid.exportWalletToBsms(wallet.toBridge())

    @Throws(NCNativeException::class)
    fun exportPsbtToMk4(
        walletId: String,
        txId: String,
    ) = nunchukAndroid.exportPsbtToMk4(walletId, txId)

    @Throws(NCNativeException::class)
    fun exportRawPsbtToMk4(
        psbt: String,
    ) = nunchukAndroid.exportRawPsbtToMk4(psbt)

    @Throws(NCNativeException::class)
    fun importTransactionFromMk4(
        walletId: String,
        records: Array<NdefRecord>,
    ) = nunchukAndroid.importTransactionFromMk4(walletId, records)

    /** Converts MK4 NDEF records to a PSBT string (no wallet import). */
    @Throws(NCNativeException::class)
    fun getPsbtFromMk4(records: Array<NdefRecord>): String? =
        nunchukAndroid.getPsbtFromMk4(records)

    fun parseWalletFromMk4(
        chain: Int,
        records: Array<NdefRecord>,
    ) = nunchukAndroid.parseWalletFromMk4(chain, records)

    @Throws(NCNativeException::class)
    fun importWalletFromMk4(
        chain: Int,
        records: Array<NdefRecord>,
    ) = nunchukAndroid.importWalletFromMk4(chain, records)

    @Throws(NCNativeException::class)
    fun getPrimaryKeyAddress(mnemonic: String, passphrase: String) =
        nunchukAndroid.getPrimaryKeyAddress(
            mnemonic = mnemonic,
            passphrase = passphrase
        )

    @Throws(NCNativeException::class)
    fun signLoginMessage(mnemonic: String, passphrase: String, message: String) =
        nunchukAndroid.signLoginMessage(
            mnemonic = mnemonic,
            passphrase = passphrase,
            message = message
        )

    @Throws(NCNativeException::class)
    fun signLoginMessageImpl(masterSignerId: String, message: String) =
        nunchukAndroid.signLoginMessageImpl(
            masterSignerId = masterSignerId,
            message = message
        )

    @Throws(NCNativeException::class)
    fun getMasterFingerprint(mnemonic: String, passphrase: String) =
        nunchukAndroid.getMasterFingerprint(
            mnemonic = mnemonic,
            passphrase = passphrase,
        )

    @Throws(NCNativeException::class)
    fun getPrimaryKeys(chain: Int, storagePath: String) =
        nunchukAndroid.getPrimaryKeys(
            chain = chain,
            storagePath = storagePath,
        )

    @Throws(NCNativeException::class)
    fun parseBtcUri(
        uri: String,
    ) = nunchukAndroid.parseBtcUri(uri)

    @Throws(NCNativeException::class)
    fun setSelectedWallet(walletId: String) = nunchukAndroid.setSelectedWallet(walletId)

    @Throws(NCNativeException::class)
    fun getColdCardWallets(records: Array<NdefRecord>) = nunchukAndroid.getColdCardWallets(records)

    @Throws(NCNativeException::class)
    fun createWallet2(wallet: Wallet): Wallet = nunchukAndroid.createWallet2(wallet.toBridge())

    @Throws(NCNativeException::class)
    fun deletePrimaryKey(): Boolean = nunchukAndroid.deletePrimaryKey()

    @Throws(NCNativeException::class)
    fun generateColdCardHealthCheckMessage(
        derivationPath: String,
        message: String? = null,
    ): Array<NdefRecord> =
        nunchukAndroid.generateColdCardHealthCheckMessage(derivationPath, message)

    @Throws(NCNativeException::class)
    fun generateColdCardHealthCheckMessageString(
        derivationPath: String,
        message: String = "",
        addressType: AddressType = AddressType.LEGACY,
    ): String =
        nunchukAndroid.generateColdCardHealthCheckMessageString(
            derivationPath,
            message,
            addressType.ordinal
        )

    @Throws(NCNativeException::class)
    fun extractColdcardMessageSignatureFromQr(qrData: List<String>): String =
        nunchukAndroid.extractColdcardMessageSignatureFromQr(qrData)

    @Throws(NCNativeException::class)
    fun extractColdcardMessageSignature(value: String): String =
        nunchukAndroid.extractColdcardMessageSignature(value)

    /** Message-signing request file for a Passport (microSD "Sign a Message"). */
    @Throws(NCNativeException::class)
    fun generatePassportMessageSigning(
        derivationPath: String,
        message: String,
        addressType: AddressType = AddressType.LEGACY,
    ): String =
        nunchukAndroid.generatePassportMessageSigning(derivationPath, message, addressType.ordinal)

    /** Message-signing request file for a Krux (SD card). */
    @Throws(NCNativeException::class)
    fun generateKruxMessageSigning(
        derivationPath: String,
        message: String,
        addressType: AddressType = AddressType.LEGACY,
    ): String =
        nunchukAndroid.generateKruxMessageSigning(derivationPath, message, addressType.ordinal)

    /** Signature out of any device's reply: an armored signed-message file or a bare base64. */
    @Throws(NCNativeException::class)
    fun extractMessageSignature(value: String): String =
        nunchukAndroid.extractMessageSignature(value)

    @Throws(NCNativeException::class)
    fun extractMessageSignatureFromQr(qrData: List<String>): String =
        nunchukAndroid.extractMessageSignatureFromQr(qrData)

    /**
     * Message-signing request for a device that speaks the Specter QR format (Jade, SeedSigner):
     * `signmessage <path> ascii:<message>`, one frame.
     */
    @Throws(NCNativeException::class)
    fun generateMessageSigningQR(
        derivationPath: String,
        message: String,
    ): List<String> = nunchukAndroid.generateMessageSigningQR(derivationPath, message)

    /**
     * RFC2440 signed-message block for a signature produced outside the SDK, at an address the
     * caller resolves itself (BitBox signs below the signer's own path).
     */
    @Throws(NCNativeException::class)
    fun exportBitcoinSignedMessage(
        message: String,
        address: String,
        signature: String,
    ): String = nunchukAndroid.exportBitcoinSignedMessage(message, address, signature)

    @Throws(NCNativeException::class)
    fun exportBBQRJSON(
        value: String,
        minVersion: Int = 1,
        maxVersion: Int = 40,
    ): List<String> =
        nunchukAndroid.exportBBQRJSON(value, minVersion, maxVersion)

    @Throws(NCNativeException::class)
    fun healthCheckColdCard(signer: SingleSigner, records: Array<NdefRecord>): ColdCardHealth =
        nunchukAndroid.healthCheckColdCard(signer, records)

    @Throws(NCNativeException::class)
    fun isValidDerivationPath(path: String): Boolean = nunchukAndroid.isValidDerivationPath(path)

    @Throws(NCNativeException::class)
    fun getSignerFromMasterSigner(masterSignerId: String, path: String): SingleSigner =
        nunchukAndroid.getSignerFromMasterSigner(masterSignerId, path)

    @Throws(NCNativeException::class)
    fun getSignerFromMasterSigner(
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
        index: Int,
    ) = nunchukAndroid.getSignerFromMasterSignerByIndex(
        masterSignerId,
        walletType,
        addressType,
        index
    )

    @Throws(NCNativeException::class)
    fun getSignerFromTapsignerMasterSigner(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
        index: Int,
    ) = nunchukAndroid.getSignerFromTapsignerMasterSigner(
        isoDep = isoDep,
        cvc = cvc,
        masterSignerId = masterSignerId,
        walletType = walletType,
        addressType = addressType,
        index = index
    )

    @Throws(NCNativeException::class)
    fun getDefaultSignerFromMasterSigner(
        masterSignerId: String,
        walletType: Int,
        addressType: Int,
    ): SingleSigner =
        nunchukAndroid.getDefaultSignerFromMasterSigner(masterSignerId, walletType, addressType)

    @Throws(NCNativeException::class)
    fun parseJsonSigners(
        str: String,
        type: SignerType,
    ): List<SingleSigner> = nunchukAndroid.parseJsonSigners(str, type)

    @Throws(NCNativeException::class)
    fun verifyTapSignerBackup(
        backUpKey: String,
        decryptionKey: String,
        masterSignerId: String,
    ): Boolean = nunchukAndroid.verifyTapSignerBackup(backUpKey, decryptionKey, masterSignerId)

    @Throws(NCNativeException::class)
    fun verifyTapSignerBackupContent(
        content: ByteArray,
        backUpKey: String,
        masterSignerId: String,
    ): Boolean = nunchukAndroid.verifyTapSignerBackupContent(content, backUpKey, masterSignerId)

    @Throws(NCNativeException::class)
    fun verifyColdCardBackup(
        data: ByteArray,
        backUpKey: String,
        masterSignerId: String,
    ) = nunchukAndroid.verifyColdCardBackup(data, backUpKey, masterSignerId)

    @Throws(NCNativeException::class)
    fun importTapsignerMasterSignerContent(
        content: ByteArray,
        backUpKey: String,
        rawName: String,
    ): MasterSigner = nunchukAndroid.importTapsignerMasterSignerContent(content, backUpKey, rawName)

    @Throws(NCNativeException::class)
    fun importBackupKeyContent(
        content: ByteArray,
        backUpKey: String,
        rawName: String,
    ): MasterSigner = nunchukAndroid.importBackupKeyContent(content, backUpKey, rawName)

    @Throws(NCNativeException::class)
    fun hasWallet(
        walletId: String,
    ) = nunchukAndroid.hasWallet(walletId)

    @Throws(NCNativeException::class)
    fun addTapSigner(
        cardId: String,
        xfp: String,
        name: String,
        version: String,
        brithHeight: Int,
        isTestNet: Boolean,
        replace: Boolean
    ) = nunchukAndroid.addTapSigner(cardId, xfp, name, version, brithHeight, isTestNet, replace)

    // region Satochip (card = app-implemented callbacks, see SatochipCard)

    @Throws(NCNativeException::class)
    fun satochipGetMasterFingerprint(card: SatochipCard): String =
        nunchukAndroid.satochipGetMasterFingerprint(card)

    @Throws(NCNativeException::class)
    fun satochipGetXpub(
        card: SatochipCard,
        path: String,
        isTestnet: Boolean,
        capabilities: SatochipCapabilities = SatochipCapabilities(),
    ): String = nunchukAndroid.satochipGetXpub(
        card, path, isTestnet,
        capabilities.supportsTaproot, capabilities.supportsTaprootMultisig,
    )

    @Throws(NCNativeException::class)
    fun satochipImportSeedFromMnemonic(card: SatochipCard, mnemonic: String, passphrase: String = "") =
        nunchukAndroid.satochipImportSeedFromMnemonic(card, mnemonic, passphrase)

    @Throws(NCNativeException::class)
    fun createSatochipMasterSigner(
        card: SatochipCard,
        name: String,
        capabilities: SatochipCapabilities = SatochipCapabilities(),
        progress: SatochipProgress? = null,
    ): MasterSigner = nunchukAndroid.createSatochipMasterSigner(
        card, name, progress,
        capabilities.supportsTaproot, capabilities.supportsTaprootMultisig,
    )

    @Throws(NCNativeException::class)
    fun cacheSatochipMasterSignerXPub(
        card: SatochipCard,
        masterSignerId: String,
        capabilities: SatochipCapabilities = SatochipCapabilities(),
        progress: SatochipProgress? = null,
    ) = nunchukAndroid.cacheSatochipMasterSignerXPub(
        card, masterSignerId, progress,
        capabilities.supportsTaproot, capabilities.supportsTaprootMultisig,
    )

    @Throws(NCNativeException::class)
    fun getSignerFromSatochipMasterSigner(
        card: SatochipCard,
        masterSignerId: String,
        path: String,
        capabilities: SatochipCapabilities = SatochipCapabilities(),
    ): SingleSigner = nunchukAndroid.getSignerFromSatochipMasterSigner(
        card, masterSignerId, path,
        capabilities.supportsTaproot, capabilities.supportsTaprootMultisig,
    )

    @Throws(NCNativeException::class)
    fun getSignerFromSatochipMasterSigner(
        card: SatochipCard,
        masterSignerId: String,
        walletType: WalletType,
        addressType: AddressType,
        index: Int,
        capabilities: SatochipCapabilities = SatochipCapabilities(),
    ): SingleSigner = nunchukAndroid.getSignerFromSatochipMasterSignerByIndex(
        card, masterSignerId, walletType.ordinal, addressType.ordinal, index,
        capabilities.supportsTaproot, capabilities.supportsTaprootMultisig,
    )

    @Throws(NCNativeException::class)
    fun signSatochipMessage(card: SatochipCard, signer: SingleSigner, message: String): String =
        nunchukAndroid.signSatochipMessage(card, signer, message)

    @Throws(NCNativeException::class)
    fun signSatochipTransaction(
        card: SatochipCard,
        walletId: String,
        txId: String,
        progress: SatochipProgress? = null,
    ): Transaction = nunchukAndroid.signSatochipTransaction(card, walletId, txId, progress)

    /** For a wallet without local storage, e.g. the sign-in dummy transaction. */
    @Throws(NCNativeException::class)
    fun signSatochipPsbt(
        card: SatochipCard,
        wallet: Wallet,
        psbt: String,
        progress: SatochipProgress? = null,
    ): String = nunchukAndroid.signSatochipPsbt(card, wallet.toBridge(), psbt, progress)

    @Throws(NCNativeException::class)
    fun generateHealthCheckMessage(): String = nunchukAndroid.generateHealthCheckMessage()
    // endregion

    /**
     * Registers a Satochip master signer by fingerprint without a card session (assisted sync).
     * libnunchuk validates [xfp] (8 hex chars) and stores it lowercased as the master signer id.
     */
    @Throws(NCNativeException::class)
    fun addSatochip(xfp: String, name: String) = nunchukAndroid.addSatochip(xfp, name)

    @Throws(NCNativeException::class)
    fun signerTypeFromStr(signerType: String): SignerType =
        nunchukAndroid.signerTypeFromStr(signerType)

    @Throws(NCNativeException::class)
    fun importPsbt(walletId: String, psbt: String): Transaction =
        nunchukAndroid.importPsbt(walletId, psbt)

    @Throws(NCNativeException::class)
    fun signHealthCheckMessage(signer: SingleSigner, messagesToSign: String) =
        nunchukAndroid.signHealthCheckMessage(signer, messagesToSign)

    @Throws(NCNativeException::class)
    fun signHealthCheckMessageTapSigner(
        isoDep: IsoDep,
        cvc: String,
        signer: SingleSigner,
        messagesToSign: String,
    ) = nunchukAndroid.signHealthCheckMessageTapSigner(isoDep, cvc, signer, messagesToSign)

    @Throws(NCNativeException::class)
    fun signHealthCheckMessageTapSignerSignIn(
        signer: SingleSigner,
        isoDep: IsoDep,
        cvc: String,
        messagesToSign: String,
    ) = nunchukAndroid.signHealthCheckMessageTapSignerSignIn(signer, isoDep, cvc, messagesToSign)

    @Throws(NCNativeException::class)
    fun signMessageColdCard(derivationPath: String, messagesToSign: String) =
        nunchukAndroid.signMessageColdCard(derivationPath, messagesToSign)

    @Throws(NCNativeException::class)
    fun createRequestToken(signature: String, fingerprint: String) =
        nunchukAndroid.createRequestToken(signature, fingerprint)

    @Throws(NCNativeException::class)
    fun getHealthCheckMessage(body: String): String = nunchukAndroid.getHealthCheckMessage(body)

    @Throws(NCNativeException::class)
    fun getHealthCheckDummyTxMessage(walletId: String, body: String) =
        nunchukAndroid.getHealthCheckDummyTxMessage(walletId, body)

    @Throws(NCNativeException::class)
    fun getDummyTx(walletId: String, message: String) = nunchukAndroid.getDummyTx(walletId, message)

    @Throws(NCNativeException::class)
    fun getSignInDummyTx(message: String) = nunchukAndroid.getSignInDummyTx(message)

    @Throws(NCNativeException::class)
    fun getDummyTxByByteArray(walletId: String, fileData: ByteArray) =
        nunchukAndroid.getDummyTxByByteArray(walletId, fileData)

    @Throws(NCNativeException::class)
    fun getSignInDummyTxByByteArray(fileData: ByteArray) =
        nunchukAndroid.getSignInDummyTxByByteArray(fileData)

    @Throws(NCNativeException::class)
    fun exportKeystoneDummyTransaction(txToSign: String, density: Int) =
        nunchukAndroid.exportKeystoneDummyTransaction(txToSign, density)

    @Throws(NCNativeException::class)
    fun parseKeystoneDummyTransaction(qrs: List<String>) =
        nunchukAndroid.parseKeystoneDummyTransaction(qrs)

    @Throws(NCNativeException::class)
    fun getDummyTransactionSignature(signer: SingleSigner, psbt: String) =
        nunchukAndroid.getDummyTransactionSignature(signer, psbt)

    @Throws(NCNativeException::class)
    fun getColdcardSignatureFromPsbt(signer: SingleSigner, records: Array<NdefRecord>) =
        nunchukAndroid.getColdcardSignatureFromPsbt(signer, records)

    @Throws(NCNativeException::class)
    fun extractColdcardSignatureFromRecords(records: Array<NdefRecord>): String =
        nunchukAndroid.extractColdcardSignatureFromRecords(records)

    fun updateTransactionSchedule(walletId: String, txId: String, broadcastTime: Long) =
        nunchukAndroid.updateTransactionSchedule(walletId, txId, broadcastTime)

    @Throws(NCNativeException::class)
    fun forceRefreshWallet(walletId: String) =
        nunchukAndroid.forceRefreshWallet(walletId)

    @Throws(NCNativeException::class)
    fun analyzeQr(qrs: List<String>): Double = nunchukAndroid.analyzeQr(qrs)

    @Throws(NCNativeException::class)
    fun hashSHA256(data: String): String = nunchukAndroid.hashSHA256(data)

    @Throws(NCNativeException::class)
    fun lockCoin(walletId: String, txId: String, vout: Int): Boolean =
        nunchukAndroid.lockCoin(walletId, txId, vout)

    fun unlockCoin(walletId: String, txId: String, vout: Int): Boolean =
        nunchukAndroid.unlockCoin(walletId, txId, vout)

    @Throws(NCNativeException::class)
    fun addToCoinTag(walletId: String, txId: String, tagId: Int, vout: Int): Boolean =
        nunchukAndroid.addToCoinTag(walletId, txId, tagId, vout)

    @Throws(NCNativeException::class)
    fun removeFromCoinTag(walletId: String, txId: String, tagId: Int, vout: Int): Boolean =
        nunchukAndroid.removeFromCoinTag(walletId, txId, tagId, vout)

    @Throws(NCNativeException::class)
    fun addToCoinCollection(
        walletId: String,
        txId: String,
        collectionId: Int,
        vout: Int,
    ): Boolean = nunchukAndroid.addToCoinCollection(walletId, txId, collectionId, vout)

    @Throws(NCNativeException::class)
    fun removeFromCoinCollection(
        walletId: String,
        txId: String,
        collectionId: Int,
        vout: Int,
    ): Boolean = nunchukAndroid.removeFromCoinCollection(walletId, txId, collectionId, vout)

    @Throws(NCNativeException::class)
    fun getCoinByTag(walletId: String, tagId: Int): List<UnspentOutput> =
        nunchukAndroid.getCoinByTag(walletId, tagId)

    @Throws(NCNativeException::class)
    fun getCoinInCollection(walletId: String, collectionId: Int): List<UnspentOutput> =
        nunchukAndroid.getCoinInCollection(walletId, collectionId)

    @Throws(NCNativeException::class)
    fun getCoinTags(walletId: String): List<CoinTag> = nunchukAndroid.getCoinTags(walletId)

    @Throws(NCNativeException::class)
    fun createCoinTag(walletId: String, name: String, color: String): CoinTag =
        nunchukAndroid.createCoinTag(walletId, name, color)

    @Throws(NCNativeException::class)
    fun updateCoinTag(walletId: String, coinTag: CoinTag): Boolean =
        nunchukAndroid.updateCoinTag(walletId, coinTag)

    @Throws(NCNativeException::class)
    fun deleteCoinTag(walletId: String, tagId: Int): Boolean =
        nunchukAndroid.deleteCoinTag(walletId, tagId)

    @Throws(NCNativeException::class)
    fun getCoinCollections(walletId: String): List<CoinCollection> =
        nunchukAndroid.getCoinCollections(walletId)

    @Throws(NCNativeException::class)
    fun createCoinCollection(walletId: String, name: String): CoinCollection =
        nunchukAndroid.createCoinCollection(walletId, name)

    @Throws(NCNativeException::class)
    fun updateCoinCollection(
        walletId: String,
        coinCollection: CoinCollection,
        applyToExistingCoins: Boolean
    ): Boolean =
        nunchukAndroid.updateCoinCollection(walletId, coinCollection, applyToExistingCoins)

    @Throws(NCNativeException::class)
    fun deleteCoinCollection(walletId: String, collectionId: Int): Boolean =
        nunchukAndroid.deleteCoinCollection(walletId, collectionId)

    @Throws(NCNativeException::class)
    fun isMyAddress(walletId: String, address: String): Boolean =
        nunchukAndroid.isMyAddress(walletId, address)

    @Throws(NCNativeException::class)
    fun exportCoinControlData(walletId: String): String =
        nunchukAndroid.exportCoinControlData(walletId)

    @Throws(NCNativeException::class)
    fun importCoinControlData(walletId: String, data: String, force: Boolean) =
        nunchukAndroid.importCoinControlData(walletId, data, force)

    @Throws(NCNativeException::class)
    fun exportCoinControlBIP329(walletId: String): String =
        nunchukAndroid.exportCoinControlBIP329(walletId)

    @Throws(NCNativeException::class)
    fun importCoinControlBIP329(walletId: String, data: String) =
        nunchukAndroid.importCoinControlBIP329(walletId, data)

    @Throws(NCNativeException::class)
    fun getCoinAncestry(walletId: String, txId: String, vout: Int) =
        nunchukAndroid.getCoinAncestry(walletId, txId, vout)

    @Throws(NCNativeException::class)
    fun signMessageByTapSigner(
        isoDep: IsoDep,
        cvc: String,
        message: String,
        path: String,
        masterSignerId: String,
    ) = nunchukAndroid.signMessageByTapSigner(isoDep, cvc, message, path, masterSignerId)

    @Throws(NCNativeException::class)
    fun signMessageBySoftwareKey(
        message: String,
        path: String,
        masterSignerId: String,
    ) = nunchukAndroid.signMessageBySoftwareKey(message, path, masterSignerId)

    @Throws(NCNativeException::class)
    fun getHealthCheckPath() = nunchukAndroid.getHealthCheckPath()

    @Throws(NCNativeException::class)
    fun getRawTransaction(walletId: String, txId: String) =
        nunchukAndroid.getRawTransaction(walletId, txId)

    @Throws(NCNativeException::class)
    fun importDummyTx(dummyTransactionJson: String): Transaction? =
        nunchukAndroid.importDummyTx(dummyTransactionJson)

    @Throws(NCNativeException::class)
    fun deleteDummyTx(walletId: String, txId: String): Boolean =
        nunchukAndroid.deleteDummyTx(walletId, txId)

    @Throws(NCNativeException::class)
    fun saveDummyTxRequestToken(
        walletId: String,
        txId: String,
        requestToken: String,
    ) = nunchukAndroid.saveDummyTxRequestToken(walletId, txId, requestToken)

    @Throws(NCNativeException::class)
    fun getDummyTxRequestToken(
        walletId: String,
        txId: String,
    ) = nunchukAndroid.getDummyTxRequestToken(walletId, txId)

    @Throws(NCNativeException::class)
    fun getDummyTransactions(walletId: String): List<Transaction> =
        nunchukAndroid.getDummyTransactions(walletId)

    @Throws(NCNativeException::class)
    fun getDummyTxByTxId(walletId: String, txId: String): Transaction? =
        nunchukAndroid.getDummyTransaction(walletId, txId)

    @Throws
    fun getCurrentSignerIndex(
        xfp: String,
        walletType: Int,
        addressType: Int,
    ) = nunchukAndroid.getCurrentSignerIndex(xfp, walletType, addressType)

    @Throws
    fun getSignerByIndex(
        xfp: String,
        walletType: Int,
        addressType: Int,
        index: Int,
    ): SingleSigner? = nunchukAndroid.getSignerByIndex(xfp, walletType, addressType, index)

    @kotlin.jvm.Throws
    fun getAddressByIndex(
        wallet: Wallet,
        from: Int,
        to: Int,
    ): List<String> = nunchukAndroid.getAddressByIndex(wallet.toBridge(), from, to)

    @Throws(NCNativeException::class)
    fun getIndexFromPath(path: String): Int = nunchukAndroid.getIndexFromPath(path)

    @Throws(NCNativeException::class)
    fun getAddressPath(walletId: String, address: String): String =
        nunchukAndroid.getAddressPath(walletId = walletId, address = address)

    @Throws(NCNativeException::class)
    fun getAddressPath(walletId: String, address: String, signer: SingleSigner): String =
        nunchukAndroid.getAddressPathBySigner(walletId = walletId, address = address, signer = signer)

    @Throws(NCNativeException::class)
    fun getCoinsFromTxInputs(
        walletId: String,
        inputs: List<TxInput>,
    ): List<UnspentOutput> = nunchukAndroid.getCoinsFromTxInputs(walletId, inputs)

    @Throws(NCNativeException::class)
    fun replaceTransactionId(
        walletId: String,
        txId: String,
        newTxId: String,
    ) = nunchukAndroid.replaceTransactionId(walletId, txId, newTxId)

    @Throws(NCNativeException::class)
    fun createHotWallet() = nunchukAndroid.createHotWallet()

    @Throws(NCNativeException::class)
    fun getMnemonicFromUnbackedUpWallet(walletId: String) =
        nunchukAndroid.getMnemonicFromUnbackedUpWallet(walletId)

    @Throws(NCNativeException::class)
    fun markHotWalletExported(walletId: String) = nunchukAndroid.markHotWalletExported(walletId)

    @Throws(NCNativeException::class)
    fun recoverHotWallet(
        mnemonic: String,
        replace: Boolean
    ) = nunchukAndroid.recoverHotWallet(mnemonic, replace)

    @Throws(NCNativeException::class)
    fun exportBBQRWallet(wallet: Wallet, density: Int) =
        nunchukAndroid.exportBBQRWallet(wallet.toBridge(), density)

    @Throws(NCNativeException::class)
    fun exportBBQRTransaction(psbt: String, density: Int) =
        nunchukAndroid.exportBBQRTransaction(psbt, density)

    @Throws(NCNativeException::class)
    fun createSoftwareSignerFromMasterXprv(
        name: String,
        xprv: String,
        isPrimary: Boolean,
        replace: Boolean,
        primaryDecoyPin: String
    ) = nunchukAndroid.createSoftwareSignerFromMasterXprv(
        name,
        xprv,
        isPrimary,
        replace,
        primaryDecoyPin
    )

    @Throws(NCNativeException::class)
    fun isValidXPrv(xprv: String) = nunchukAndroid.isValidXPrv(xprv)

    @Throws(NCNativeException::class)
    fun getBip32Path(
        walletType: WalletType,
        addressType: AddressType,
        index: Int
    ) = nunchukAndroid.getBip32Path(walletType.ordinal, addressType.ordinal, index)

    @Throws(NCNativeException::class)
    fun isDefaultBip32Path(
        path: String,
        addressType: AddressType,
        walletType: WalletType
    ): Boolean = nunchukAndroid.isDefaultBip32Path(path, addressType.ordinal, walletType.ordinal)

    @Throws(NCNativeException::class)
    fun trezorGetPublicKey(
        walletType: WalletType,
        addressType: AddressType,
        index: Int
    ) = nunchukAndroid.trezorGetPublicKey(walletType.ordinal, addressType.ordinal, index)

    @Throws(NCNativeException::class)
    fun trezorParsePublicKeyResponse(response: String) =
        nunchukAndroid.trezorParsePublicKeyResponse(response)

    @Throws(NCNativeException::class)
    fun trezorSignTransaction(
        wallet: Wallet,
        psbt: String,
        xfp: String
    ) = nunchukAndroid.trezorSignTransaction(wallet.toBridge(), psbt, xfp)

    @Throws(NCNativeException::class)
    fun trezorParseSignTransactionResponse(
        wallet: Wallet,
        psbt: String,
        xfp: String,
        response: String
    ) = nunchukAndroid.trezorParseSignTransactionResponse(wallet.toBridge(), psbt, xfp, response)

    @Throws(NCNativeException::class)
    fun trezorSignMessage(
        signer: SingleSigner,
        message: String
    ) = nunchukAndroid.trezorSignMessage(signer, message)

    @Throws(NCNativeException::class)
    fun trezorGetSignMessagePath(
        signer: SingleSigner
    ) = nunchukAndroid.trezorGetSignMessagePath(signer)

    @Throws(NCNativeException::class)
    fun trezorParseSignMessageResponse(
        response: String,
        message: String
    ) = nunchukAndroid.trezorParseSignMessageResponse(response, message)

    /**
     * Builds the signed-message result for a signature produced outside the SDK (e.g. by a
     * Ledger over BLE/USB): derives [signer]'s address and exports the RFC2440 block.
     */
    @Throws(NCNativeException::class)
    fun getSignedMessage(
        signer: SingleSigner,
        message: String,
        signature: String
    ) = nunchukAndroid.getSignedMessage(signer, message, signature)

    @Throws(NCNativeException::class)
    fun trezorGetAddress(
        wallet: Wallet,
        address: String,
        path: String
    ) = nunchukAndroid.trezorGetAddress(wallet.toBridge(), address, path)

    @Throws(NCNativeException::class)
    fun trezorParseGetAddressResponse(
        response: String
    ) = nunchukAndroid.trezorParseGetAddressResponse(response)

    // region Ledger
    @Throws(NCNativeException::class)
    fun ledgerGetMasterFingerprint(
        sessionId: String,
        transport: LedgerTransport
    ) = nunchukAndroid.ledgerGetMasterFingerprint(sessionId, transport.ordinal)

    @Throws(NCNativeException::class)
    fun ledgerGetExtendedPublicKey(
        sessionId: String,
        transport: LedgerTransport,
        walletType: WalletType,
        addressType: AddressType,
        index: Int
    ) = nunchukAndroid.ledgerGetExtendedPublicKey(
        sessionId,
        transport.ordinal,
        walletType.ordinal,
        addressType.ordinal,
        index
    )

    @Throws(NCNativeException::class)
    fun ledgerSignMessage(
        sessionId: String,
        transport: LedgerTransport,
        derivationPath: String,
        message: String
    ) = nunchukAndroid.ledgerSignMessage(sessionId, transport.ordinal, derivationPath, message)

    @Throws(NCNativeException::class)
    fun ledgerRegisterWallet(
        sessionId: String,
        transport: LedgerTransport,
        wallet: Wallet
    ) = nunchukAndroid.ledgerRegisterWallet(sessionId, transport.ordinal, wallet.toBridge())

    @Throws(NCNativeException::class)
    fun ledgerSignPsbt(
        sessionId: String,
        transport: LedgerTransport,
        wallet: Wallet,
        hmac: String,
        psbt: String
    ) = nunchukAndroid.ledgerSignPsbt(sessionId, transport.ordinal, wallet.toBridge(), hmac, psbt)

    @Throws(NCNativeException::class)
    fun ledgerGetWalletAddress(
        sessionId: String,
        transport: LedgerTransport,
        wallet: Wallet,
        hmac: String,
        addressIndex: Int,
        change: Boolean
    ) = nunchukAndroid.ledgerGetWalletAddress(
        sessionId,
        transport.ordinal,
        wallet.toBridge(),
        hmac,
        addressIndex,
        change
    )

    @Throws(NCNativeException::class)
    fun ledgerOnData(
        sessionId: String,
        data: ByteArray
    ) = nunchukAndroid.ledgerOnData(sessionId, data)

    @Throws(NCNativeException::class)
    fun ledgerResume(
        sessionId: String
    ) = nunchukAndroid.ledgerResume(sessionId)

    @Throws(NCNativeException::class)
    fun ledgerResultString(
        sessionId: String
    ) = nunchukAndroid.ledgerResultString(sessionId)

    @Throws(NCNativeException::class)
    fun getLedgerWalletHmac(
        walletId: String
    ) = nunchukAndroid.getLedgerWalletHmac(walletId)

    @Throws(NCNativeException::class)
    fun setLedgerWalletHmac(
        walletId: String,
        hmac: String
    ) = nunchukAndroid.setLedgerWalletHmac(walletId, hmac)
    // endregion Ledger

    // region BitBox
    /**
     * Starts a fresh session for [sessionId] over [transport] and begins initialization.
     * This replaces any existing session under the same id, so it is also the reconnect
     * path after a transport disconnect — the Noise session cannot be resumed.
     *
     * Read the outcome with [bitboxInitializeResult] once the step machine reaches
     * COMPLETE: check attestation first, then firmware, then whether the device is set up.
     */
    @Throws(NCNativeException::class)
    fun bitboxInitialize(
        sessionId: String,
        transport: BitBoxTransport
    ) = nunchukAndroid.bitboxInitialize(sessionId, transport.ordinal)

    @Throws(NCNativeException::class)
    fun bitboxOnData(
        sessionId: String,
        data: ByteArray
    ) = nunchukAndroid.bitboxOnData(sessionId, data)

    /** Retries an expired request on the same session — invalid after a disconnect. */
    @Throws(NCNativeException::class)
    fun bitboxResume(
        sessionId: String
    ) = nunchukAndroid.bitboxResume(sessionId)

    /** Answers an AWAITING_USER step with whether the user confirmed the pairing code. */
    @Throws(NCNativeException::class)
    fun bitboxConfirmPairing(
        sessionId: String,
        accepted: Boolean
    ) = nunchukAndroid.bitboxConfirmPairing(sessionId, accepted)

    @Throws(NCNativeException::class)
    fun bitboxGetMasterFingerprint(
        sessionId: String
    ) = nunchukAndroid.bitboxGetMasterFingerprint(sessionId)

    @Throws(NCNativeException::class)
    fun bitboxGetExtendedPublicKey(
        sessionId: String,
        derivationPath: String,
        checkOnDevice: Boolean = false
    ) = nunchukAndroid.bitboxGetExtendedPublicKey(sessionId, derivationPath, checkOnDevice)

    /** Result is a boolean — read it with [bitboxResultBoolean]. */
    @Throws(NCNativeException::class)
    fun bitboxIsWalletRegistered(
        sessionId: String,
        wallet: Wallet
    ) = nunchukAndroid.bitboxIsWalletRegistered(sessionId, wallet.toBridge())

    @Throws(NCNativeException::class)
    fun bitboxRegisterWallet(
        sessionId: String,
        wallet: Wallet
    ) = nunchukAndroid.bitboxRegisterWallet(sessionId, wallet.toBridge())

    /**
     * Signs [psbt] with [wallet]. The wallet must already be registered on the device
     * ([bitboxIsWalletRegistered] / [bitboxRegisterWallet]); unlike Ledger there is no
     * registration HMAC for the app to cache. Result is the signed PSBT.
     */
    @Throws(NCNativeException::class)
    fun bitboxSignPsbt(
        sessionId: String,
        wallet: Wallet,
        psbt: String
    ) = nunchukAndroid.bitboxSignPsbt(sessionId, wallet.toBridge(), psbt)

    /**
     * Signs [message] with the key at [derivationPath] — use [getBitBoxSignMessagePath]
     * to derive the path from the signer. Result is the signature.
     */
    @Throws(NCNativeException::class)
    fun bitboxSignMessage(
        sessionId: String,
        derivationPath: String,
        message: String
    ) = nunchukAndroid.bitboxSignMessage(sessionId, derivationPath, message)

    /**
     * Shows [wallet]'s address at [addressIndex] on the device. [change] must match the
     * value passed to GetAddresses(). Result is the address the device derived — compare
     * it with the expected one and fail verification if they differ.
     */
    @Throws(NCNativeException::class)
    fun bitboxGetWalletAddress(
        sessionId: String,
        wallet: Wallet,
        addressIndex: Int,
        change: Boolean,
        checkOnDevice: Boolean = true
    ) = nunchukAndroid.bitboxGetWalletAddress(
        sessionId,
        wallet.toBridge(),
        addressIndex,
        change,
        checkOnDevice
    )

    @Throws(NCNativeException::class)
    fun bitboxSetDeviceName(
        sessionId: String,
        name: String
    ) = nunchukAndroid.bitboxSetDeviceName(sessionId, name)

    /** [BitBoxMnemonicLength.WORDS_12] requires device firmware 9.6 or newer. */
    @Throws(NCNativeException::class)
    fun bitboxCreateNewSeed(
        sessionId: String,
        mnemonicLength: BitBoxMnemonicLength
    ) = nunchukAndroid.bitboxCreateNewSeed(sessionId, mnemonicLength.words)

    /** Recovery words are shown on the device only; as an initial backup needs fw 9.13+. */
    @Throws(NCNativeException::class)
    fun bitboxShowMnemonic(
        sessionId: String
    ) = nunchukAndroid.bitboxShowMnemonic(sessionId)

    @Throws(NCNativeException::class)
    fun bitboxRestoreFromMnemonic(
        sessionId: String
    ) = nunchukAndroid.bitboxRestoreFromMnemonic(sessionId)

    /** Result is a boolean — whether a microSD card is inserted. */
    @Throws(NCNativeException::class)
    fun bitboxCheckSdCard(
        sessionId: String
    ) = nunchukAndroid.bitboxCheckSdCard(sessionId)

    @Throws(NCNativeException::class)
    fun bitboxInsertSdCard(
        sessionId: String
    ) = nunchukAndroid.bitboxInsertSdCard(sessionId)

    /** Result is the backup list — read it with [bitboxListBackupsResult]. */
    @Throws(NCNativeException::class)
    fun bitboxListBackups(
        sessionId: String
    ) = nunchukAndroid.bitboxListBackups(sessionId)

    /** Restoring a backup is setup-only — the device must not be initialized yet. */
    @Throws(NCNativeException::class)
    fun bitboxRestoreBackup(
        sessionId: String,
        backupId: String
    ) = nunchukAndroid.bitboxRestoreBackup(sessionId, backupId)

    /** Requires device firmware 9.25 or newer. */
    @Throws(NCNativeException::class)
    fun bitboxChangePassword(
        sessionId: String
    ) = nunchukAndroid.bitboxChangePassword(sessionId)

    @Throws(NCNativeException::class)
    fun bitboxSetMnemonicPassphraseEnabled(
        sessionId: String,
        enabled: Boolean
    ) = nunchukAndroid.bitboxSetMnemonicPassphraseEnabled(sessionId, enabled)

    /** Creates or replaces the device's microSD backup. */
    @Throws(NCNativeException::class)
    fun bitboxCreateBackup(
        sessionId: String
    ) = nunchukAndroid.bitboxCreateBackup(sessionId)

    /** Verifies the microSD backup; the result is the matching backup id, if any. */
    @Throws(NCNativeException::class)
    fun bitboxCheckBackup(
        sessionId: String,
        silent: Boolean = false
    ) = nunchukAndroid.bitboxCheckBackup(sessionId, silent)

    /** Terminates in REBOOT: write the frames, then expect the device to disconnect. */
    @Throws(NCNativeException::class)
    fun bitboxFactoryReset(
        sessionId: String
    ) = nunchukAndroid.bitboxFactoryReset(sessionId)

    /**
     * Reads a signed firmware file without touching the device. Check the returned
     * product against the connected device before starting an upgrade.
     */
    @Throws(NCNativeException::class)
    fun bitboxInspectFirmware(
        signedFirmware: ByteArray
    ) = nunchukAndroid.bitboxInspectFirmware(signedFirmware)

    /** Reboots the device into its bootloader; expect a disconnect, then reconnect. */
    @Throws(NCNativeException::class)
    fun bitboxEnterFirmwareUpgrade(
        sessionId: String,
        signedFirmware: ByteArray
    ) = nunchukAndroid.bitboxEnterFirmwareUpgrade(sessionId, signedFirmware)

    /**
     * Uploads [signedFirmware] through a bootloader session. This replaces any normal
     * session under [sessionId], so a fresh [bitboxInitialize] is required afterwards.
     * Steps carry `progress`; the terminal REBOOT step ends the upgrade.
     */
    @Throws(NCNativeException::class)
    fun bitboxUpgradeFirmware(
        sessionId: String,
        product: BitBoxProduct,
        signedFirmware: ByteArray
    ) = nunchukAndroid.bitboxUpgradeFirmware(sessionId, product.ordinal, signedFirmware)

    @Throws(NCNativeException::class)
    fun bitboxBootloaderOnData(
        sessionId: String,
        data: ByteArray
    ) = nunchukAndroid.bitboxBootloaderOnData(sessionId, data)

    /** Boots the installed firmware — used when a firmware upload is rejected. */
    @Throws(NCNativeException::class)
    fun bitboxBootloaderReboot(
        sessionId: String
    ) = nunchukAndroid.bitboxBootloaderReboot(sessionId)

    /**
     * The string-shaped results: xpub, master fingerprint, address, message signature,
     * signed PSBT, and the backup id from [bitboxCheckBackup].
     */
    @Throws(NCNativeException::class)
    fun bitboxResultString(
        sessionId: String
    ) = nunchukAndroid.bitboxResultString(sessionId)

    /**
     * The boolean-shaped results: [bitboxIsWalletRegistered] and [bitboxCheckSdCard].
     */
    @Throws(NCNativeException::class)
    fun bitboxResultBoolean(
        sessionId: String
    ) = nunchukAndroid.bitboxResultBoolean(sessionId)

    /** The result of [bitboxInitialize]; null if the session holds another result. */
    @Throws(NCNativeException::class)
    fun bitboxInitializeResult(
        sessionId: String
    ) = nunchukAndroid.bitboxInitializeResult(sessionId)

    /** The result of [bitboxListBackups]; empty if the session holds another result. */
    @Throws(NCNativeException::class)
    fun bitboxListBackupsResult(
        sessionId: String
    ) = nunchukAndroid.bitboxListBackupsResult(sessionId)

    /** The device info cached on the session; valid once initialization has completed. */
    @Throws(NCNativeException::class)
    fun bitboxDeviceInfo(
        sessionId: String
    ) = nunchukAndroid.bitboxDeviceInfo(sessionId)

    /** The derivation path a BitBox signs health-check messages with. */
    @Throws(NCNativeException::class)
    fun getBitBoxSignMessagePath(
        signer: SingleSigner
    ) = nunchukAndroid.getBitBoxSignMessagePath(signer)

    /** The compact-signature P2PKH address matching [getBitBoxSignMessagePath]. */
    @Throws(NCNativeException::class)
    fun getBitBoxSignMessageAddress(
        signer: SingleSigner
    ) = nunchukAndroid.getBitBoxSignMessageAddress(signer)
    // endregion BitBox

    @Throws(NCNativeException::class)
    fun parseSignerString(xpub: String) = nunchukAndroid.parseSignerString(xpub)

    @Throws(NCNativeException::class)
    fun estimateRollOverTransactionCount(
        walletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>
    ) = nunchukAndroid.estimateRollOverTransactionCount(walletId, tags, collections)

    @Throws(NCNativeException::class)
    fun estimateRollOverAmount(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null
    ) = nunchukAndroid.estimateRollOverAmount(walletId, newWalletId, tags, collections, feeRate, useScriptPath, signingPath)

    @Throws(NCNativeException::class)
    fun draftRollOverTransactions(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null
    ) = nunchukAndroid.draftRollOverTransactions(walletId, newWalletId, tags, collections, feeRate, useScriptPath, signingPath)

    @Throws(NCNativeException::class)
    fun createRollOverTransactions(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount,
        antiFeeSniping: Boolean,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null
    ) = nunchukAndroid.createRollOverTransactions(
        walletId,
        newWalletId,
        tags,
        collections,
        feeRate,
        antiFeeSniping,
        useScriptPath,
        signingPath
    )

    @Throws(NCNativeException::class)
    fun estimateRollOver11TransactionCount(
        walletId: String,
    ) = nunchukAndroid.estimateRollOver11TransactionCount(walletId)

    @Throws(NCNativeException::class)
    fun estimateRollOver11Amount(
        walletId: String,
        newWalletId: String,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ) = nunchukAndroid.estimateRollOver11Amount(
        walletId,
        newWalletId,
        feeRate,
        useScriptPath,
        signingPath
    )

    @Throws(NCNativeException::class)
    fun draftRollOver11Transactions(
        walletId: String,
        newWalletId: String,
        feeRate: Amount,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ) = nunchukAndroid.draftRollOver11Transactions(
        walletId,
        newWalletId,
        feeRate,
        useScriptPath,
        signingPath
    )

    @Throws(NCNativeException::class)
    fun createRollOver11Transactions(
        walletId: String,
        newWalletId: String,
        feeRate: Amount,
        antiFeeSniping: Boolean = false,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ) = nunchukAndroid.createRollOver11Transactions(
        walletId,
        newWalletId,
        feeRate,
        antiFeeSniping,
        useScriptPath,
        signingPath
    )

    @Throws(NCNativeException::class)
    fun estimateRollOverFeeForSigningPaths(
        walletId: String,
        newWalletId: String,
        tags: List<CoinTag>,
        collections: List<CoinCollection>,
        feeRate: Amount
    ): List<Pair<SigningPath, Amount>> =
        nunchukAndroid.estimateRollOverFeeForSigningPaths(
            walletId,
            newWalletId,
            tags,
            collections,
            feeRate
        )

    @Throws(NCNativeException::class)
    fun estimateRollOver11FeeForSigningPaths(
        walletId: String,
        newWalletId: String,
        feeRate: Amount
    ): List<Pair<SigningPath, Amount>> =
        nunchukAndroid.estimateRollOver11FeeForSigningPaths(
            walletId,
            newWalletId,
            feeRate
        )

    /**
     * Addresses of the wallet that received coins more than once, with their unspent coins.
     * Empty addresses (every coin spent) are only included when [includeEmpty] is true.
     */
    @Throws(NCNativeException::class)
    fun getReusedAddresses(
        walletId: String,
        includeEmpty: Boolean = false,
    ): List<ReusedAddress> = nunchukAndroid.getReusedAddresses(walletId, includeEmpty)

    /**
     * Fee of moving every unspent coin on reused addresses, per signing path (miniscript wallets).
     * [feeRate] of -1 lets the library pick the rate.
     */
    @Throws(NCNativeException::class)
    fun estimateConsolidateFeeForSigningPaths(
        walletId: String,
        feeRate: Amount = Amount(-1),
        separateAddress: Boolean = false,
    ): List<Pair<SigningPath, Amount>> =
        nunchukAndroid.estimateConsolidateFeeForSigningPaths(walletId, feeRate, separateAddress)

    /**
     * Drafts the transactions that move every unspent coin on reused addresses to new addresses
     * of the same wallet: one transaction when [separateAddress] is false, otherwise one per address.
     * For a miniscript wallet, pass [useScriptPath] = true together with the chosen [signingPath].
     * The library skips a transaction it cannot build without throwing, so the result may hold
     * fewer transactions than expected (or none).
     */
    @Throws(NCNativeException::class)
    fun draftConsolidateTransactions(
        walletId: String,
        feeRate: Amount = Amount(-1),
        separateAddress: Boolean = false,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): List<Transaction> = nunchukAndroid.draftConsolidateTransactions(
        walletId, feeRate, separateAddress, useScriptPath, signingPath
    )

    /**
     * Creates the transactions drafted by [draftConsolidateTransactions].
     */
    @Throws(NCNativeException::class)
    fun createConsolidateTransactions(
        walletId: String,
        feeRate: Amount = Amount(-1),
        separateAddress: Boolean = false,
        useScriptPath: Boolean = false,
        signingPath: SigningPath? = null,
    ): List<Transaction> = nunchukAndroid.createConsolidateTransactions(
        walletId, feeRate, separateAddress, useScriptPath, signingPath
    )

    @Throws(NCNativeException::class)
    fun exportWalletToPortal(
        walletId: String,
    ) = nunchukAndroid.exportWalletToPortal(walletId)

    @Throws(NCNativeException::class)
    fun getAddressIndex(
        walletId: String,
        address: String,
    ) = nunchukAndroid.getAddressIndex(walletId, address)

    @Throws(NCNativeException::class)
    fun createNewDecoyPin(
        storagePath: String,
        pin: String,
    ) = nunchukAndroid.createNewDecoyPin(storagePath, pin)

    @Throws(NCNativeException::class)
    fun changeDecoyPin(
        storagePath: String,
        oldPin: String,
        newPin: String,
    ) = nunchukAndroid.changeDecoyPin(storagePath, oldPin, newPin)

    @Throws(NCNativeException::class)
    fun decoyPinExists(
        storagePath: String,
        pin: String
    ) = nunchukAndroid.decoyPinExists(storagePath, pin)

    /**
     * Moves (keep = false) or copies (keep = true) the Guest wallets, signers and chain databases
     * into [account]. Safe to call while the account instance is open; call getWallets() after.
     * Throws INVALID_STATE when the account already has a wallet or signer, INVALID_PARAMETER
     * for an empty or decoy account. An interrupted move resumes on the next init.
     */
    @Throws(NCNativeException::class)
    fun migrateGuestToAccount(
        storagePath: String,
        account: String,
        passphrase: String = "",
        keep: Boolean = false,
    ) = nunchukAndroid.migrateGuestToAccount(storagePath, account, passphrase, keep)

    /**
     * Wallets and master signers in Guest storage, summed over all chains. Readable while an
     * account instance is open.
     */
    @Throws(NCNativeException::class)
    fun getGuestWalletSignerCount(
        storagePath: String,
        passphrase: String = "",
    ): Pair<Int, Int> = nunchukAndroid.getGuestWalletSignerCount(storagePath, passphrase)
        .let { it[0] to it[1] }

    @Throws(NCNativeException::class)
    fun markAddressAsUsed(
        walletId: String,
        address: String,
    ) = nunchukAndroid.markAddressAsUsed(walletId, address)

    @Throws(NCNativeException::class)
    fun cloneWallet(
        walletId: String,
        decoyPin: String,
    ) = nunchukAndroid.cloneWallet(walletId, decoyPin)

    @Throws(NCNativeException::class)
    fun getFreeGroupWalletConfig(addressType: AddressType): GlobalGroupWalletConfig =
        nunchukAndroid.getGlobalGroupWalletConfig(addressType.ordinal)

    @Throws(NCNativeException::class)
    fun updateGroupSandbox(
        groupId: String,
        name: String,
        m: Int,
        n: Int,
        addressType: Int,
        scriptTmpl: String = "",
    ) = if (scriptTmpl.isNotEmpty()) {
        nunchukAndroid.updateGroupSandboxWithScript(groupId, name, scriptTmpl, addressType)
    } else {
        nunchukAndroid.updateGroupSandbox(groupId, name, m, n, addressType)
    }

    @Throws(NCNativeException::class)
    fun recoverFreeGroupWallet(walletId: String) =
        nunchukAndroid.recoverFreeGroupWallet(walletId)

    @Throws(NCNativeException::class)
    fun checkGroupWalletExists(walletId: String) = nunchukAndroid.checkGroupWalletExists(walletId)

    @Throws(NCNativeException::class)
    fun addSignerToGroup(
        groupId: String,
        signer: SingleSigner,
        index: Int,
        keyName: String = ""
    ) = if (keyName.isNotEmpty()) {
        nunchukAndroid.addSignerToGroupWithName(groupId, signer, keyName)
    } else {
        nunchukAndroid.addSignerToGroup(groupId, signer, index)
    }

    @Throws(NCNativeException::class)
    fun removeSignerFromGroup(
        groupId: String,
        index: Int,
        keyName: String = ""
    ) = if (keyName.isNotEmpty()) {
        nunchukAndroid.removeSignerFromGroupWithName(groupId, keyName)
    } else {
        nunchukAndroid.removeSignerFromGroup(groupId, index)
    }

    @Throws(NCNativeException::class)
    fun finalizeGroup(
        groupId: String,
        keySetIndexes: Set<Int>
    ) = nunchukAndroid.finalizeGroup(groupId, keySetIndexes)

    @Throws(NCNativeException::class)
    fun getGroupWallets() = nunchukAndroid.getGroupWallets()

    @Throws(NCNativeException::class)
    fun getGroups() = nunchukAndroid.getGroups()

    @Throws(NCNativeException::class)
    fun enableGroupWallet(
        osName: String,
        osVersion: String,
        appVersion: String,
        deviceClass: String,
        deviceId: String,
        accessToken: String
    ) = nunchukAndroid.enableGroupWallet(
        osName,
        osVersion,
        appVersion,
        deviceClass,
        deviceId,
        accessToken
    )

    @Throws(NCNativeException::class)
    fun joinGroupWallet(
        sandboxUrl: String,
    ): GroupSandbox = nunchukAndroid.joinGroupWallet(sandboxUrl)

    @Throws(NCNativeException::class)
    fun sendGroupWalletMessage(
        walletId: String,
        message: String,
        singleSigner: SingleSigner?
    ) = nunchukAndroid.sendGroupWalletMessage(walletId, message, singleSigner)

    @Throws(NCNativeException::class)
    fun getGroupWalletMessages(
        walletId: String,
        page: Int,
        pageSize: Int
    ) = nunchukAndroid.getGroupWalletMessages(walletId, page, pageSize)

    @Throws(NCNativeException::class)
    fun updateGroupWalletConfig(
        walletId: String,
        chatRetentionDays: Int,
    ) = nunchukAndroid.updateGroupWalletConfig(walletId, chatRetentionDays)

    @Throws(NCNativeException::class)
    fun getGroupWalletConfig(
        walletId: String,
    ) = nunchukAndroid.getGroupWalletConfig(walletId)

    @Throws(NCNativeException::class)
    fun getGroupSandbox(
        groupId: String,
    ) = nunchukAndroid.getGroupSandbox(groupId)

    @Throws(NCNativeException::class)
    fun createGroupSandbox(
        name: String,
        m: Int,
        n: Int,
        addressType: AddressType,
        scriptTmpl: String = "",
    ) = if (scriptTmpl.isNotEmpty()) {
        nunchukAndroid.createGroupSandboxWithScript(name, scriptTmpl, addressType.ordinal)
    } else {
        nunchukAndroid.createGroupSandbox(name, m, n, addressType.ordinal)
    }

    @Throws(NCNativeException::class)
    fun getWalletDescriptor(
        walletId: String,
        descriptorPath: DescriptorPath,
    ) = nunchukAndroid.getWalletDescriptor(walletId, descriptorPath.ordinal)

    @Throws(NCNativeException::class)
    fun deleteGroupSandbox(
        groupId: String,
    ) = nunchukAndroid.deleteGroupSandbox(groupId)

    @Throws(NCNativeException::class)
    fun getGroupOnline(
        groupId: String,
    ) = nunchukAndroid.getGroupOnline(groupId)

    @Throws(NCNativeException::class)
    fun registerGlobalListener() = nunchukAndroid.registerGlobalListener()

    @Throws(NCNativeException::class)
    fun startConsumeGroupEvent() = nunchukAndroid.startConsumeGroupEvent()

    @Throws(NCNativeException::class)
    fun stopConsumeGroupEvent() = nunchukAndroid.stopConsumeGroupEvent()

    @Throws(NCNativeException::class)
    fun getGroupDeviceUID() = nunchukAndroid.getGroupDeviceUID()

    @Throws(NCNativeException::class)
    fun getGroupWalletUnreadMessagesCount(
        walletId: String,
    ) = nunchukAndroid.getGroupWalletUnreadMessagesCount(walletId)

    @Throws(NCNativeException::class)
    fun setGroupWalletLastReadMessage(
        walletId: String,
        messageId: String,
    ) = nunchukAndroid.setGroupWalletLastReadMessage(walletId, messageId)

    @Throws(NCNativeException::class)
    fun joinGroupWalletById(
        groupId: String,
    ) = nunchukAndroid.joinGroupWalletById(groupId)

    @Throws(NCNativeException::class)
    fun setSlotOccupied(
        groupId: String,
        index: Int,
        value: Boolean,
        keyName: String = ""
    ) = if (keyName.isNotEmpty()) {
        nunchukAndroid.setSlotOccupiedWithName(groupId, keyName, value)
    } else {
        nunchukAndroid.setSlotOccupied(groupId, index, value)
    }

    @Throws(NCNativeException::class)
    fun getSignerFromTapsignerMasterSigner(
        isoDep: IsoDep,
        cvc: String,
        masterSignerId: String,
        path: String
    ) = nunchukAndroid.getSignerFromTapsignerMasterSignerByPath(isoDep, cvc, masterSignerId, path)

    @Throws(NCNativeException::class)
    fun createReplaceGroup(walletId: String) = nunchukAndroid.createReplaceGroup(walletId)

    @Throws(NCNativeException::class)
    fun acceptReplaceGroup(walletId: String, groupId: String) =
        nunchukAndroid.acceptReplaceGroup(walletId, groupId)

    @Throws(NCNativeException::class)
    fun declineReplaceGroup(walletId: String, groupId: String) =
        nunchukAndroid.declineReplaceGroup(walletId, groupId)

    @Throws(NCNativeException::class)
    fun getReplaceGroups(walletId: String) = nunchukAndroid.getReplaceGroups(walletId)

    @Throws(NCNativeException::class)
    fun decryptGroupWalletId(walletId: String) = nunchukAndroid.decryptGroupWalletId(walletId)

    @Throws(NCNativeException::class)
    fun decryptGroupTxId(walletId: String, txId: String) =
        nunchukAndroid.decryptGroupTxId(walletId, txId)

    @Throws(NCNativeException::class)
    fun getDeprecatedGroupWallets(): List<String> = nunchukAndroid.getDeprecatedGroupWallets()

    @Throws(NCNativeException::class)
    fun previewGroupPlatformKeyPolicyUpdate(
        walletId: String,
        policies: GroupPlatformKeyPolicies,
    ) = nunchukAndroid.previewGroupPlatformKeyPolicyUpdate(walletId, policies)

    @Throws(NCNativeException::class)
    fun requestGroupPlatformKeyPolicyUpdate(
        walletId: String,
        policies: GroupPlatformKeyPolicies,
    ) = nunchukAndroid.requestGroupPlatformKeyPolicyUpdate(walletId, policies)

    @Throws(NCNativeException::class)
    fun getGroupDummyTransactions(walletId: String) =
        nunchukAndroid.getGroupDummyTransactions(walletId)

    @Throws(NCNativeException::class)
    fun getGroupDummyTransaction(walletId: String, dummyTransactionId: String) =
        nunchukAndroid.getGroupDummyTransaction(walletId, dummyTransactionId)

    @Throws(NCNativeException::class)
    fun signGroupDummyTransaction(
        walletId: String,
        dummyTransactionId: String,
        signatures: List<String>,
    ) = nunchukAndroid.signGroupDummyTransaction(walletId, dummyTransactionId, signatures)

    @Throws(NCNativeException::class)
    fun cancelGroupDummyTransaction(walletId: String, dummyTransactionId: String) =
        nunchukAndroid.cancelGroupDummyTransaction(walletId, dummyTransactionId)

    @Throws(NCNativeException::class)
    fun importGroupDummyTx(dummyTransaction: GroupDummyTransaction): Transaction? =
        nunchukAndroid.importGroupDummyTx(dummyTransaction)

    @Throws(NCNativeException::class)
    fun getGroupTransactionState(walletId: String, txId: String) =
        nunchukAndroid.getGroupTransactionState(walletId, txId)

    @Throws(NCNativeException::class)
    fun getGroupWalletAlertCount(walletId: String) =
        nunchukAndroid.getGroupWalletAlertCount(walletId)

    @Throws(NCNativeException::class)
    fun getGroupWalletAlerts(walletId: String, page: Int, pageSize: Int) =
        nunchukAndroid.getGroupWalletAlerts(walletId, page, pageSize)

    @Throws(NCNativeException::class)
    fun markGroupWalletAlertViewed(walletId: String, alertId: String) =
        nunchukAndroid.markGroupWalletAlertViewed(walletId, alertId)

    @Throws(NCNativeException::class)
    fun dismissGroupWalletAlert(walletId: String, alertId: String) =
        nunchukAndroid.dismissGroupWalletAlert(walletId, alertId)

    @Throws(NCNativeException::class)
    fun enableGroupPlatformKey(
        groupId: String,
        names: List<String> = emptyList(),
    ): GroupSandbox = nunchukAndroid.enableGroupPlatformKey(groupId, names)

    @Throws(NCNativeException::class)
    fun disableGroupPlatformKey(groupId: String): GroupSandbox =
        nunchukAndroid.disableGroupPlatformKey(groupId)

    @Throws(NCNativeException::class)
    fun setGroupPlatformKeyPolicies(
        groupId: String,
        policies: GroupPlatformKeyPolicies,
    ): GroupSandbox = nunchukAndroid.setGroupPlatformKeyPolicies(groupId, policies)

    @Throws(NCNativeException::class)
    fun getMnemonicFromUnbackedUpKey(signerId: String) =
        nunchukAndroid.getMnemonicFromUnbackedUpKey(signerId)

    @Throws(NCNativeException::class)
    fun createMiniscriptTemplateBySelection(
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
    ): String = nunchukAndroid.createMiniscriptTemplateBySelection(
        multisignType = multisignType,
        m = m,
        n = n,
        newM = newM,
        newN = newN,
        timelockType = timelockType,
        timeUnit = timeUnit,
        time = time,
        addressType = addressType,
        reuseSigner = reuseSigner
    )

    @Throws(NCNativeException::class)
    fun createMiniscriptTemplateByCustom(
        input: String,
        addressType: Int,
    ): MiniscriptTemplateResult =
        nunchukAndroid.createMiniscriptTemplateByCustom(input, addressType)

    @Throws(NCNativeException::class)
    fun getScriptNodeFromMiniscript(miniscriptTemplate: String): ScriptNodeResult =
        nunchukAndroid.getScriptNodeFromMiniscript(miniscriptTemplate)

    @Throws(NCNativeException::class)
    fun createMiniscriptWallet(
        miniscriptTemplate: String,
        signerMap: Map<String, SingleSigner>,
        name: String,
        description: String,
        addressType: Int,
        allowUsedSigner: Boolean,
        decoyPin: String,
    ): Wallet = nunchukAndroid.createMiniscriptWallet(
        miniscriptTemplate = miniscriptTemplate,
        signerMap = signerMap,
        name = name,
        description = description,
        addressType = addressType,
        allowUsedSigner = allowUsedSigner,
        decoyPin = decoyPin
    )

    @Throws(NCNativeException::class)
    fun getCurrentIndexFromMasterSigner(mastersignerId: String, walletType: Int, addressType: Int) =
        nunchukAndroid.getCurrentIndexFromMasterSigner(mastersignerId, walletType, addressType)

    @Throws(NCNativeException::class)
    fun getTimelockedCoins(
        walletId: String,
        inputs: List<TxInput>
    ): Pair<Long, List<UnspentOutput>> =
        nunchukAndroid.getTimelockedCoins(walletId, inputs)

    @Throws(NCNativeException::class)
    fun estimateFeeForSigningPaths(
        walletId: String,
        outputs: Map<String, Amount>,
        inputs: List<TxInput>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean,
        replaceTxId: String
    ): List<Pair<SigningPath, Amount>> =
        nunchukAndroid.estimateFeeForSigningPaths(
            walletId,
            outputs,
            inputs,
            feeRate,
            subtractFeeFromAmount,
            replaceTxId
        )

    @Throws(NCNativeException::class)
    fun isPreimageRevealed(walletId: String, txId: String, hash: ByteArray): Boolean =
        nunchukAndroid.isPreimageRevealed(walletId, txId, hash)

    @Throws(NCNativeException::class)
    fun revealPreimage(
        walletId: String,
        txId: String,
        hash: ByteArray,
        preimage: ByteArray
    ): Boolean =
        nunchukAndroid.revealPreimage(walletId, txId, hash, preimage)

    @Throws(NCNativeException::class)
    fun isSatisfiable(walletId: String, nodeId: IntArray, psbt: String): Boolean =
        nunchukAndroid.isSatisfiable(walletId, nodeId, psbt)

    @Throws(NCNativeException::class)
    fun getTimelockedUntil(walletId: String, txId: String): Pair<Long, MiniscriptTimelockBased> =
        nunchukAndroid.getTimelockedUntil(walletId, txId)

    @Throws(NCNativeException::class)
    fun clearScriptNodeCache(walletId: String) = nunchukAndroid.clearScriptNodeCache(walletId)

    @Throws(NCNativeException::class)
    fun getKeySetStatus(walletId: String, nodeId: IntArray, txId: String) =
        nunchukAndroid.getKeySetStatus(walletId, nodeId, txId)

    @Throws(NCNativeException::class)
    fun getCoinsGroupedBySubPolicies(walletId: String, nodeId: IntArray, txId: String) =
        nunchukAndroid.getCoinsGroupedBySubPolicies(walletId, nodeId, txId)

    @Throws(NCNativeException::class)
    fun getSpendableNowAmount(walletId: String): Amount =
        nunchukAndroid.getSpendableNowAmount(walletId)

    @Throws(NCNativeException::class)
    fun getTransactionSigners(walletId: String, txId: String): List<SingleSigner> =
        nunchukAndroid.getTransactionSigners(walletId, txId)

    @Throws(NCNativeException::class)
    fun createLiquidWallet(signer: SingleSigner): Wallet =
        nunchukAndroid.createLiquidWalletFromSigner(signer)

    @Throws(NCNativeException::class)
    fun createLiquidWallet(mnemonic: String = "", passphrase: String = ""): Wallet =
        nunchukAndroid.createLiquidWalletFromMnemonic(mnemonic, passphrase)

    @Throws(NCNativeException::class)
    fun draftLiquidTransaction(
        walletId: String,
        outputs: Map<String, Map<String, Amount>>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean = false,
    ): Transaction =
        nunchukAndroid.draftLiquidTransaction(walletId, outputs, feeRate, subtractFeeFromAmount)

    @Throws(NCNativeException::class)
    fun createLiquidTransaction(
        walletId: String,
        outputs: Map<String, Map<String, Amount>>,
        feeRate: Amount,
        memo: String,
        subtractFeeFromAmount: Boolean = false,
    ): Transaction =
        nunchukAndroid.createLiquidTransaction(walletId, outputs, feeRate, memo, subtractFeeFromAmount)

    @Throws(NCNativeException::class)
    fun estimateFeeForLiquidTransaction(
        walletId: String,
        outputs: Map<String, Map<String, Amount>>,
        feeRate: Amount,
        subtractFeeFromAmount: Boolean = false,
    ): Amount =
        nunchukAndroid.estimateFeeForLiquidTransaction(walletId, outputs, feeRate, subtractFeeFromAmount)

    @Throws(NCNativeException::class)
    fun signLiquidTransaction(walletId: String, txId: String, device: Device): Transaction =
        nunchukAndroid.signLiquidTransaction(walletId, txId, device)

    @Throws(NCNativeException::class)
    fun getAddressAssets(walletId: String, address: String): Map<String, Amount> =
        nunchukAndroid.getAddressAssets(walletId, address)

    @Throws(NCNativeException::class)
    fun getAssetBalance(walletId: String, assetIdHex: String): Amount =
        nunchukAndroid.getAssetBalance(walletId, assetIdHex)

    @Throws(NCNativeException::class)
    fun getUSDTAssetId(): String = nunchukAndroid.getUSDTAssetId()

    @Throws(NCNativeException::class)
    fun getLBTCAssetId(): String = nunchukAndroid.getLBTCAssetId()

    @Throws(NCNativeException::class)
    fun getTimelockTemplate(timelockType: Int, timeUnit: Int, time: Long): String =
        nunchukAndroid.getTimelockTemplate(timelockType, timeUnit, time)

}
