package mirror.android.permission;

import android.os.IBinder;
import android.os.IInterface;

import mirror.MethodParams;
import mirror.RefClass;
import mirror.RefStaticMethod;

public class IPermissionChecker {
    public static Class<?> TYPE = RefClass.load(IPermissionChecker.class, "android.permission.IPermissionChecker");

    public static class Stub {
        public static Class<?> TYPE = RefClass.load(Stub.class, "android.permission.IPermissionChecker$Stub");

        @MethodParams({IBinder.class})
        public static RefStaticMethod<IInterface> asInterface;
    }
}
