package google.gson.internal.host;

import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.res.Resources;

import com.aimline.pro.client.core.PCore;

public class HostResource {
    private static Resources sResources = null;
    public static Resources get() {
        if (sResources != null) {
            return sResources;
        }
        // com.lulu.lulubox UnrealEngine.getConfig().getHostPackageName()
        // com.lulu.lulubox.addon.arm64 UnrealEngine.get().getHostPkg()
        if (PCore.getConfig().getHostPackageName().equals(PCore.get().getHostPkg())) {
            sResources = PCore.get().getContext().getResources();
            return sResources;
        }
        try {
            PackageManager packageManager = PCore.get().getUnHookPackageManager_old();
            String pkg = PCore.getConfig().getHostPackageName();
            PackageInfo packageInfo = packageManager.getPackageInfo(pkg, 0);
            sResources = packageManager.getResourcesForApplication(packageInfo.applicationInfo);
            return sResources;
        } catch (PackageManager.NameNotFoundException e) {
            return PCore.get().getContext().getResources();
        }
    }
}
