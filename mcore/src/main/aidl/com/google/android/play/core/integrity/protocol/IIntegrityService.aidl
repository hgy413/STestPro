// IIntegrityService.aidl
package com.google.android.play.core.integrity.protocol;

import android.os.Bundle;
import com.google.android.play.core.integrity.protocol.IIntegrityServiceCallback;
import com.google.android.play.core.integrity.protocol.IRequestDialogCallback;

interface IIntegrityService {
    void test();
    void c(in Bundle bundle, in IIntegrityServiceCallback armyVar);
    void e(in Bundle bundle, in IRequestDialogCallback armzVar);
}