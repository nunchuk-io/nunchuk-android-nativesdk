package com.nunchuk.android.satochip

import androidx.annotation.Keep

/**
 * Card callbacks for libnunchuk's Satochip APIs. The app implements them with Satochip-Java on one
 * open, PIN-verified session, e.g.
 * `getExtendedKey(path) = sdk.cardBip32GetExtendedKey(path, 0x40, null)`.
 * libnunchuk calls them synchronously during the native call; an exception aborts the call.
 */
@Keep
interface SatochipCard {
    /** `[pubkey, chainCode]` */
    fun getExtendedKey(path: String): Array<ByteArray>
    fun signTransactionHash(keyNumber: Int, hash: ByteArray): ByteArray
    fun taprootTweakPrivateKey(keyNumber: Int, tweak: ByteArray, bypass: Boolean): ByteArray
    fun signSchnorrHash(hash: ByteArray): ByteArray
    fun musig2GenerateNonce(keyNumber: Int, aggPk: ByteArray, msg: ByteArray, extra: ByteArray): Array<ByteArray>
    fun musig2Sign(keyNumber: Int, secNonce: ByteArray, b: ByteArray, ea: ByteArray, rHasEvenY: Boolean, ggaccIs1: Boolean): ByteArray
    fun importSeed(seed: ByteArray)
}

@Keep
fun interface SatochipProgress {
    fun onProgress(percent: Int): Boolean
}

@Keep
data class SatochipCapabilities(
    val supportsTaproot: Boolean = false,
    val supportsTaprootMultisig: Boolean = false,
)
