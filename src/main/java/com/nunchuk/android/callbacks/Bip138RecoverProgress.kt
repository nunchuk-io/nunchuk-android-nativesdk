package com.nunchuk.android.callbacks

import androidx.annotation.Keep

/** Called synchronously on the recovering thread, before the first key and after each one. */
@Keep
fun interface Bip138RecoverProgress {
    /** Return false to cancel the recovery (NCNativeException with code -1034). */
    fun onProgress(checkedKeys: Int, totalKeys: Int): Boolean
}
