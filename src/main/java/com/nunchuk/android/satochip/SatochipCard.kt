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
    /** An empty [tweak] means no script tree; pass it to Satochip-Java unchanged. */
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
