package com.nunchuk.android.model

import android.os.Parcelable
import kotlinx.parcelize.Parcelize

/**
 * An address of a wallet that received coins more than once.
 *
 * @param unspentOutputs the coins still unspent on this address
 * @param hasSpent true when coins have already been spent from this address
 */
@Parcelize
data class ReusedAddress(
    val address: String,
    val unspentOutputs: List<UnspentOutput>,
    val hasSpent: Boolean,
) : Parcelable
