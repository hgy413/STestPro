// IIntegrityServiceCallback.aidl
package com.google.android.play.core.integrity.protocol;

import android.os.Bundle;

interface IIntegrityServiceCallback {
    void test();
    void a(in Bundle bundle);
}