package mirror.android.app;

import mirror.RefClass;
import mirror.RefObject;

public class ApplicationPackageManager {
    public static Class<?> TYPE = RefClass.load(ApplicationPackageManager.class, "android.app.ApplicationPackageManager");
    public static RefObject<Object> mPM;
}
