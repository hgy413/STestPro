package google.gson.internal.host;

import android.content.Context;

import com.aimline.pro.client.core.PCore;
import com.aimline.pro.helper.utils.VLog;


public class HostHelper {
    private static final String TAG = "hHelper";
    private static Context sContext;

    public static Context getHostAppContext() {
        if (sContext != null) {
            return sContext;
        }

        if (PCore.getConfig().getHostPackageName().equals(PCore.get().getHostPkg())) {
            VLog.e(TAG, "same:" + PCore.getConfig().getHostPackageName());
            sContext = PCore.get().getContext();
        } else {
            try {
                String pkg = PCore.getConfig().getHostPackageName();
                VLog.e(TAG, "no same:" + pkg);
                sContext = createPackageContext(pkg);
            } catch (Throwable e) {
                sContext = PCore.get().getContext();
            }
        }
        return sContext;
    }

    private static Context createPackageContext(String packageName) {
        try {
            Context hostContext = PCore.get().getContext();
            return hostContext.createPackageContext(packageName,
                    Context.CONTEXT_INCLUDE_CODE | Context.CONTEXT_IGNORE_SECURITY);
        } catch (Throwable e) {
            return PCore.get().getContext();
        }
    }
}
