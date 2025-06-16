package mirror.android.permission;

import android.os.IInterface;

import mirror.RefClass;
import mirror.RefObject;

public class PermissionCheckerManager {
    public static Class<?> TYPE = RefClass.load(PermissionCheckerManager.class, "android.permission.PermissionCheckerManager");
    public static RefObject<IInterface> mService;
}
