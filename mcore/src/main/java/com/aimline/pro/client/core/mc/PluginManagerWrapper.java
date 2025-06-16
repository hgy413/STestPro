package com.aimline.pro.client.core.mc;

import android.accounts.Account;
import android.app.ActivityManager.RunningAppProcessInfo;
import android.app.ActivityManager.RunningServiceInfo;
import android.app.ActivityManager.RunningTaskInfo;
import android.app.Application;
import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.ServiceConnection;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageStats;
import android.content.pm.ResolveInfo;
import android.graphics.drawable.Drawable;
import android.os.Bundle;
import android.util.Log;
import android.util.SparseArray;

import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/*
 * level:debug  tag:maHook | is:crash | tag: PlatSdk
 * */
public class PluginManagerWrapper {
    private static final String TAG = "PMW";

    private static Application sApplicationProxyInstance;
    private static PluginManagerWrapper sInstance;

    private Context mContext;
    private int mCurProtocalVersion = Integer.MAX_VALUE;

    public PluginManagerWrapper() {
    }

    public static PluginManagerWrapper getInstance() {
        if (sInstance == null) {
            sInstance = new PluginManagerWrapper();
        }

        return sInstance;
    }

    public void onCreate(Application application) {
        Application applicationProxy = this.getApplicationProxyInstance();
        if (applicationProxy != null) {
            applicationProxy.onCreate();
        }
    }

    public void attachBaseContext(Application application, Context context) {
        this.mContext = application;
        Application applicationProxy = getApplicationProxyInstance();
        if (applicationProxy != null) {
            try {
                invokeMethod(applicationProxy, "attachBaseContext", new Class[]{Context.class}, new Object[]{context});
            } catch (Throwable e) {
                e.printStackTrace();
            }
        }
    }

    public Application getApplicationProxyInstance() {
        if (sApplicationProxyInstance == null) {
            try {
                // com.excelliance.kxqp.platform.ApplicationProxy 这个代码来自于lbvmrt.jar
                sApplicationProxyInstance = (Application) Class.forName("com.excelliance.kxqp.platform.ApplicationProxy").getDeclaredMethod("getInstance").invoke(null);
            } catch (Throwable t) {
                t.printStackTrace();
            }
        }

        return sApplicationProxyInstance;
    }

    public boolean isPtLoaded() {
        try {
            return Class.forName("com.excelliance.kxqp.platform.ApplicationProxy") != null;
        } catch (ClassNotFoundException classNotFoundException0) {
            classNotFoundException0.printStackTrace();
            return false;
        }
    }

    private static Object invokeMethod(Object obj, String methodName, Class[] parameterTypes, Object[] args) throws InvocationTargetException {
        if (obj == null) {
            return null;
        }
        try {
            Method declaredMethod = obj.getClass().getDeclaredMethod(methodName, parameterTypes);
            declaredMethod.setAccessible(true);
            return declaredMethod.invoke(obj, args);
        } catch (NoSuchMethodException noSuchMethodException) {
            noSuchMethodException.printStackTrace();
            return null;
        } catch (IllegalAccessException illegalAccessException) {
            illegalAccessException.printStackTrace();
            return null;
        }
    }

    private Object call(int iCode, Object[] args) {
        Application applicationProxyInstance = this.getApplicationProxyInstance();
        if (applicationProxyInstance != null) {
            try {
                return invokeMethod(applicationProxyInstance, "call", new Class[]{Integer.TYPE, Object[].class}, new Object[]{iCode, args});
            } catch (Exception e) {
                throw new RuntimeException(e);
            }
        } else {
            return null;
        }
    }

    private Object callNoException(int iCode, Object[] args) {
        try {
            return call(iCode, args);
        } catch (Exception e) {
            e.printStackTrace();
            return null;
        }
    }

    private int getProtocalVersion() {
        if (this.mCurProtocalVersion == Integer.MAX_VALUE) {
            Object callNoException = callNoException(0, new Object[0]);
            if (callNoException instanceof Integer) {
                this.mCurProtocalVersion = (Integer) callNoException;
            }
        }
        return this.mCurProtocalVersion;
    }

    public boolean isServiceReady() {
        Object callNoException = callNoException(1, null);
        if (callNoException instanceof Boolean) {
            return ((Boolean) callNoException).booleanValue();
        }
        return false;
    }

    public void addServiceConnection(ServiceConnection serviceConnection) {
        callNoException(2, new Object[]{serviceConnection});
    }

    public void waitForServiceReady() {
        callNoException(8, null);
    }

    public PackageInfo getPackageInfo(int userId, String packageName, int flags) {
        Object result;
        if (getProtocalVersion() >= 2) {
            result = call(23, new Object[]{userId, packageName, flags});
        } else {
            result = call(4, new Object[]{packageName, flags});
        }
        if (result instanceof PackageInfo) {
            return (PackageInfo) result;
        }
        return null;
    }

    public PackageInfo getPackageInfo(String packageName, int flags) {
        return getPackageInfo(0, packageName, flags);
    }

    // PlatSdk              com....multiaccounts  D  installApp re = 1, apk = com.miniclip.carrom, apkPath = /data/app/com.miniclip.carrom-zbiUuqk8IrbVVly-8HA-zw==/base.apk, c = 0, 80010002
    public int installPackage(int userId, String packageName, int flags) {
        Object result;
        if (getProtocalVersion() >= 2) {
            result = call(24, new Object[]{userId, packageName, flags});
        } else {
            result = call(5, new Object[]{packageName, flags});
        }
        if (result instanceof Integer) {
            return (Integer) result;
        }

        return -1111;
    }

    // [PMW.call]:call(25, ret:null, obj:0, com.miniclip.eightballpool, 65536
    public void removePackage(int userId, String packageName, int flags) {
        if (getProtocalVersion() >= 2) {
            call(25, new Object[]{userId, packageName, flags});
        } else {
            call(6, new Object[]{packageName, flags});
        }
    }

    /*
    *   ArrayList packageNameArray = new ArrayList();
        Intent intent = new Intent("android.net.conn.CONNECTIVITY_CHANGE");
        packageNameArray.add("com.tencent.mm");
        PluginManagerWrapper.getInstance().forwardBroadcast(intent, packageNameArray);
    * */
    public void forwardBroadcast(Intent intent, List<String> pkgNameList) {
        this.forwardBroadcast(0, intent, pkgNameList);
    }

    public void forwardBroadcast(int userId, Intent intent, List<String> pkgNameList) {
        if (getProtocalVersion() >= 2) {
            call(27, new Object[]{userId, intent, pkgNameList});
        } else {
            call(9, new Object[]{intent, pkgNameList});
        }
    }

    /*
    PlatSdk              com....multiaccounts  D  run: sRes = 0
    返回 -100003 表示不支持 REQUIRE_SECURE_ENV
    * */
    public int startActivity(int userId, Intent intent) {
        Object result;
        if (getProtocalVersion() >= 2) {
            result = call(28, new Object[]{userId, intent});
        } else {
            result = call(10, new Object[]{intent});
        }

        if (result instanceof Integer) {
            return (Integer) result;
        }

        return -1111;
    }

    public List<Integer> getAllVirtualUsers() {
        if (getProtocalVersion() >= 2) {
            Object listObj = call(20, null);
            if (listObj instanceof List) {
                return (List) listObj;
            }
        }

        ArrayList emptyRet = new ArrayList();
        emptyRet.add(0);
        return emptyRet;
    }

    public int newVirtualUser() {
        if (getProtocalVersion() >= 2) {
            Object ret = call(21, null);
            if (ret instanceof Integer) {
                return (Integer) ret;
            }
        }

        return -1111;
    }

    public void deleteVirtualUser(int var1) {
        if (getProtocalVersion() >= 2) {
            call(22, new Object[]{var1});
        }
    }

    public List<String> getUnavailblePackages(int var1) {
        if (getProtocalVersion() >= 2) {
            Object var2 = call(29, new Object[]{var1});
            if (var2 instanceof List) {
                return (List) var2;
            }
        }

        return new ArrayList(0);
    }

    /*
    *  public static void fakeDeviceInfo(int v, FakeDeviceInfo fakeDeviceInfo0) {
        String fakeDevice = fakeDeviceInfo0.fakeDevice;
        String fakeModel = fakeDeviceInfo0.fakeModel;
        String fakeProduct = fakeDeviceInfo0.fakeProduct;
        String fakeBrand = fakeDeviceInfo0.fakeBrand;
        HashMap hashMap = new HashMap();
        hashMap.put("ro.product.brand", fakeBrand);
        hashMap.put("ro.product.model", fakeModel);
        hashMap.put("ro.product.name", fakeProduct);
        hashMap.put("ro.product.device", fakeDevice);
        String FINGERPRINT = Build.FINGERPRINT;
        String realDevice = fakeDeviceInfo0.realDevice;
        String realModel = fakeDeviceInfo0.realModel;
        String realProduct = fakeDeviceInfo0.realProduct;
        String realBrand = fakeDeviceInfo0.realBrand;
        String s9 = FakeDeviceInfoUtil.a(FakeDeviceInfoUtil.a(FakeDeviceInfoUtil.a(FakeDeviceInfoUtil.a(FINGERPRINT, realDevice, fakeDevice), realModel, fakeModel), realProduct, fakeProduct), realBrand, fakeBrand);
        hashMap.put("ro.build.fingerprint", s9);
        if(v > 0) {
            hashMap.put("wifiinfo.ssid", FakeDeviceInfoUtil.b(5));
        }

        LogUtil.b("FakeDeviceInfoUtil", "fakeDeviceInfo: fingerprint = " + FINGERPRINT + "=>" + s9 + "\ndevices = " + realDevice + "=>" + fakeDevice + "\nmodel = " + realModel + "=>" + fakeModel + "\nproduct = " + realProduct + "=>" + fakeProduct + "\nbrand = " + realBrand + "=>" + fakeBrand);
        PluginManagerWrapper pmw = PluginManagerWrapper.getInstance();
        pmw.fakeDeviceInfo(v, 1);
        pmw.updateDeviceFakeInfo(v, hashMap);
    }
    * */
    public int fakeDeviceInfo(int userId, int argInt) {
        if (getProtocalVersion() < 2) {
            return -1111;
        }
        Object ret = call(30, new Object[]{userId, argInt, false});
        if (ret instanceof Integer) {
            return ((Integer) ret).intValue();
        }
        return -1111;
    }

    public List<ResolveInfo> queryIntentActivities(Context context, int oneUid, Intent intent) {
        int MINI_PROGRAM__THUMB_LENGHT = 131072;
        Object ret = callNoException(31, new Object[]{oneUid, intent, intent.resolveType(context), MINI_PROGRAM__THUMB_LENGHT});
        if (ret instanceof List) {
            return (List) ret;
        }
        return new ArrayList(0);
    }

    public CharSequence loadLabel(int var1, ResolveInfo resolveInfo) {
        Object ret = call(32, new Object[]{var1, resolveInfo});
        if (ret instanceof CharSequence) {
            return (CharSequence) ret;
        }
        return null;
    }

    public List<RunningAppProcessInfo> getRunningAppProcesses(int userId) {
        this.getProtocalVersion();
        Object ret = call(40, new Object[]{userId});
        return ret instanceof List ? (List) ret : new ArrayList(0);
    }

    /*
     * getAppList: hashMap.get("pkg") 这里可以拿到所有可以运行的包名和进程名
     * {5680={pss=242811, process=com.miniclip.carrom, pkg=com.miniclip.carrom},
     *  5750={pss=91060, process=com.google.android.gms, pkg=com.google.android.gms},
     * 5753={pss=104642, process=com.google.android.gms.persistent, pkg=com.google.android.gms},
     * 5847={pss=158123, process=com.facebook.katana, pkg=com.facebook.katana},
     * 5916={pss=58926, process=com.google.process.gservices, pkg=com.google.android.gsf},
     * 6434={pss=129265, process=com.android.vending, pkg=com.android.vending},
     *  6500={pss=57957, process=com.google.process.gapps, pkg=com.google.android.gsf},
     *  6651={pss=92795, process=com.google.android.gms.unstable, pkg=com.google.android.gms},
     *  6908={pss=80993, process=com.android.vending:background, pkg=com.android.vending},
     * 7233={pss=33040, process=com.android.vending:quick_launch, pkg=com.android.vending},
     * 7348={pss=49999, process=com.android.vending:instant_app_installer, pkg=com.android.vending}}
     * */
    public SparseArray<HashMap> getRunningAppMemoryInfos(int userId) {
        if (getProtocalVersion() >= 3) {
            Object ret = call(41, new Object[]{userId});
            if (ret instanceof SparseArray) {
                return (SparseArray) ret;
            }
        }

        return new SparseArray(0);
    }

    public void forceStopPackage(int userId, String packageName) {
        if (getProtocalVersion() >= 3) {
            call(44, new Object[]{userId, packageName});
        }
    }

    public ApplicationInfo getApplicationInfo(int userId, String pkgName, int flags) {
        if (getProtocalVersion() >= 3) {
            Object ret = call(45, new Object[]{userId, pkgName, flags});
            if (ret instanceof ApplicationInfo) {
                return (ApplicationInfo) ret;
            }
        }

        return null;
    }

    public CharSequence loadAppLabel(int var1, ApplicationInfo applicationInfo) {
        if (getProtocalVersion() >= 3) {
            Object ret = call(50, new Object[]{var1, applicationInfo});
            if (ret instanceof CharSequence) {
                return (CharSequence) ret;
            }
        }

        return null;
    }

    /*
    *   Intent intent = new Intent();
        intent.setComponent(new ComponentName("com.android.vending", "com.google.android.finsky.services.PackageUpdateService"));
        PluginManagerWrapper.getInstance().startService(0, intent);
    * */
    public ComponentName startService(int userId, Intent intent) {
        if (getProtocalVersion() >= 3) {
            Object ret = call(52, new Object[]{userId, intent});
            if (ret instanceof ComponentName) {
                return (ComponentName) ret;
            }
        }

        return null;
    }

    /*
     * TAG:VMCapFlagUtil,LOG:updateFlag: uid = 0 packageName = com.miniclip.eightballpool flag = 72057594037927936:100000000000000000000000000000000000000000000000000000000:[56]
     * 72057594037927936 = 0x100000000000000;
     * */
    public boolean updatePackageCapFlag(int userId, String packageName, long flags, boolean isClear) {
        if (getProtocalVersion() >= 3) {
            Object ret = call(53, new Object[]{userId, packageName, flags, isClear});
            if (ret instanceof Boolean) {
                return (Boolean) ret;
            }
        }

        return false;
    }

    public void preStartProcess(int userId, String packageName, int flags, Intent intent) {
        if (getProtocalVersion() >= 3) {
            call(54, new Object[]{userId, packageName, flags, intent});
        }
    }

    public int installPackagePlugin(int userId, String packageName, String pluginName, int flags) {
        Object ret = call(59, new Object[]{userId, packageName, pluginName, flags});
        if (ret instanceof Integer) {
            return ((Integer) ret).intValue();
        }
        return -1111;
    }

    public int deletePackagePlugin(int userId, String packageName, String pluginName, int flags) {
        Object ret = call(60, new Object[]{userId, packageName, pluginName, flags});
        if (ret instanceof Integer) {
            return ((Integer) ret).intValue();
        }
        return -1111;
    }

    public boolean setNetProxyConfigFile(int userId, String packageName, String netProxy) {
        Object call = call(67, new Object[]{userId, packageName, netProxy});
        return (call instanceof Boolean) && ((Boolean) call).booleanValue();
    }

    public boolean setAmsForeground(int i) {
        Object call = call(72, new Object[]{Integer.valueOf(i)});
        return (call instanceof Boolean) && ((Boolean) call).booleanValue();
    }

    public boolean setExternalStorageRedirectPaths(int userId, String packageName, String[] redirectPaths) {
        Object ret = call(68, new Object[]{Integer.valueOf(userId), packageName, redirectPaths});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public boolean setGmsState(int iState) {
        Object ret = call(76, new Object[]{Integer.valueOf(iState)});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public Integer getGmsState() {
        Object ret = call(77, new Object[0]);
        if (ret instanceof Integer) {
            return (Integer) ret;
        }
        return -1111;
    }

    public boolean setPackageDataDirConfig(int userId, String packageName, String config) {
        Object ret = call(80, new Object[]{Integer.valueOf(userId), packageName, config});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public String getPackageDataDirConfig(int userId, String packageName) {
        Object ret = call(81, new Object[]{userId, packageName});
        if (ret != null && (ret instanceof String)) {
            return (String) ret;
        }
        return null;
    }

    public final boolean setAccountTypeConfig(int userId, String accountType, String str2) {
        Object ret = call(82, new Object[]{Integer.valueOf(userId), accountType, str2});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    // etAccountTypeConfig(0, "com.google");
    public final String getAccountTypeConfig(int userId, String accountType) {
        Object ret = call(83, new Object[]{Integer.valueOf(userId), accountType});
        if (ret instanceof String) {
            return (String) ret;
        }
        return null;
    }

    // getAccountsByConfig(0, "com.google", "*ALL*")
    public final HashMap<String, ArrayList<Account>> getAccountsByConfig(int userId, String accountType, String flags) {
        Object ret = call(84, new Object[]{userId, accountType, flags});
        return ret instanceof HashMap ? (HashMap) ret : null;
    }

    public final boolean removeAccountExplicitlyWithConfig(int userId, Account account, String flags) {
        Object ret = call(85, new Object[]{Integer.valueOf(userId), account, flags});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public Bundle execCommand(List<String> list, Map<String, String> map, String pkgPath, int index, Bundle bundle) {
        Object ret = call(86, new Object[]{list, map, pkgPath, index, bundle});
        if (ret instanceof Bundle) {
            return (Bundle) ret;
        }
        return null;
    }

    /*
     * reinstallGoogleApp:
     *   clearApplicationUserDataWithConfig(0, pkgName, "*CURRENT*");
     * showClearGameDataDialog:
     *   clearApplicationUserDataWithConfig(0, excellianceAppInfo.getAppPackageName(), "*ALL*");
     * */
    public void clearApplicationUserDataWithConfig(int userId, String packageName, String flags) {
        call(87, new Object[]{userId, packageName, flags});
    }

    public void clearApplicationUserData(int userId, String packageName) {
        call(69, new Object[]{Integer.valueOf(userId), packageName});
    }

    /*
     * deleteApplicationCacheFilesWithConfig(0, "com.android.vending", "*CURRENT*");
     * deleteApplicationCacheFilesWithConfig(0, "com.google.android.play.games", "*CURRENT*");
     * */
    public void deleteApplicationCacheFilesWithConfig(int userId, String packageName, String flags) {
        call(88, new Object[]{userId, packageName, flags});
    }

    public boolean registerUiEvent(int userId, String packageName, long flags, boolean z) {
        Object ret = call(89, new Object[]{userId, packageName, flags, z});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public boolean setPackageLocation(int userId, String packageName, boolean z, double d, double d2) {
        Object ret = call(92, new Object[]{Integer.valueOf(userId), packageName, Boolean.valueOf(z), Double.valueOf(d), Double.valueOf(d2)});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public boolean setNetProxyDisabledState(int userId, String packageName, int i2, boolean z) {
        Object call = call(95, new Object[]{userId, packageName, i2, z});
        return (call instanceof Boolean) && ((Boolean) call).booleanValue();
    }

    public boolean getNetProxyDisabledState(int userId, String packageName) {
        Object ret = call(96, new Object[]{userId, packageName});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public Bundle getAssistantInfo(int index) {
        Object ret = call(97, new Object[]{index});
        if (ret instanceof Bundle) {
            return (Bundle) ret;
        }
        return null;
    }

    /*
     * setIncompatiblePackagesForPackage(0, "com.android.vending", new String[]{"__ALL_EXTERNAL__"});
     * */
    public boolean setIncompatiblePackagesForPackage(int userId, String packageName, String[] strArr) {
        Object call = call(100, new Object[]{userId, packageName, strArr});
        return (call instanceof Boolean) && ((Boolean) call).booleanValue();
    }

    public String[] getIncompatiblePackagesForPackage(int userId, String packageName) {
        Object ret = call(101, new Object[]{userId, packageName});
        if (ret instanceof String[]) {
            return (String[]) ret;
        }
        return null;
    }

    public int getInstallCompleteWarningCode(int userId, String packageName) {
        Object ret = call(102, new Object[]{userId, packageName});
        if (ret instanceof Integer) {
            return ((Integer) ret).intValue();
        }
        return 0;
    }

    public int updateDeviceFakeInfo(int userId, Map<String, String> map) {
        Object ret = call(103, new Object[]{userId, map});
        if (ret instanceof Integer) {
            return ((Integer) ret).intValue();
        }
        return 0;
    }

    public boolean setNetProxyConfigOption(int userId, String packageName, int proxyConfigOption) {
        Object ret = call(104, new Object[]{userId, packageName, proxyConfigOption});
        return (ret instanceof Boolean) && ((Boolean) ret).booleanValue();
    }

    public int getNetProxyConfigOption(int userId, String packageName) {
        Object ret = call(105, new Object[]{userId, packageName});
        if (ret instanceof Integer) {
            return ((Integer) ret).intValue();
        }
        return 0;
    }

    public boolean setDbtHookOptions(int userId, String packageName, Bundle bundle) {
        Object ret = call(110, new Object[]{userId, packageName, bundle});
        if (ret instanceof Boolean) {
            return ((Boolean) ret).booleanValue();
        }
        return false;
    }

    public boolean setPackageOverrideVersion(int userId, String appPackageName, long verCode, String verName) {
        Object ret = call(113, new Object[]{userId, appPackageName, verCode, verName});
        if (ret instanceof Boolean) {
            return ((Boolean) ret).booleanValue();
        }
        return false;
    }

    public boolean setPackageAndroidId(int userId, String packageName, String androidId) {
        Object ret = call(115, new Object[]{Integer.valueOf(userId), packageName, androidId});
        if (ret instanceof Boolean) {
            return ((Boolean) ret).booleanValue();
        }
        return false;
    }

    public String getPackageAndroidId(int userId, String packageName) {
        Object ret = call(116, new Object[]{Integer.valueOf(userId), packageName});
        if (ret instanceof String) {
            return (String) ret;
        }
        return null;
    }

    public boolean setPackageLocale(int userId, String packageName, String locale) {
        Object ret = call(119, new Object[]{userId, packageName, locale});
        if (ret instanceof Boolean) {
            return ((Boolean) ret).booleanValue();
        }
        return false;
    }

    public boolean setPackageImsi(int userId, String packageName, String imsi) {
        Object call = call(123, new Object[]{userId, packageName, imsi});
        if (call instanceof Boolean) {
            return ((Boolean) call).booleanValue();
        }
        return false;
    }

    public boolean setSandboxType(int userId, String pkgName, int sandBoxType) {
        Object result = call(132, new Object[]{userId, pkgName, sandBoxType});
        return (result instanceof Boolean) && (Boolean) result;
    }

    public int checkSandbox(int userId, String pkgName) {
        Object result = call(133, new Object[]{userId, pkgName});
        if (result instanceof Integer) {
            return (Integer) result;
        }
        return -1;
    }

    public boolean setPackageInstallerState(int iState) {
        Object ret = call(143, new Object[]{iState});
        return ((ret instanceof Boolean)) && (((Boolean) ret).booleanValue());
    }

    public Integer getPackageInstallerState() {
        Object ret = call(144, new Object[0]);
        if (ret instanceof Integer) {
            return (Integer) ret;
        }
        return -1111;
    }

    public boolean setAutoInstallState(int iState) {
        Object ret = call(78, new Object[]{iState});
        return ((ret instanceof Boolean)) && (((Boolean) ret).booleanValue());
    }

    public Integer getAutoInstallState() {
        Object ret = call(79, new Object[0]);
        return (ret instanceof Integer) ? ((Integer) ret) : ((int) -1111);
    }

    public boolean setAnrCaptureState(int iState) {
        Object ret = call(145, new Object[]{iState});
        return ((ret instanceof Boolean)) && (((Boolean) ret).booleanValue());
    }

    public int getAnrCaptureState() {
        Object ret = call(146, new Object[0]);
        return (ret instanceof Integer) ? ((int) (((Integer) ret))) : -1111;
    }

    public int getHiddenApiState() {
        Object ret = callNoException(154, new Object[0]);
        return (ret instanceof Integer) ? ((int) (((Integer) ret))) : -1111;
    }

    public boolean setObbCachePath(int userId, String packageName, String s1) {
        Object ret = call(141, new Object[]{userId, packageName, s1});
        return (ret instanceof Boolean) ? ((Boolean) ret).booleanValue() : false;
    }

    public String getObbCachePath(int userId, String packageName) {
        Object ret = call(142, new Object[]{userId, packageName});
        return (ret instanceof String) ? ((String) ret) : null;
    }

    public boolean setVirtualExternalStoragePath(int userId, String packageName, String s1) {
        Object ret = call(139, new Object[]{userId, packageName, s1});
        return (ret instanceof Boolean) ? ((Boolean) ret).booleanValue() : false;
    }

    public String getVirtualExternalStoragePath(int userId, String packageName) {
        Object ret = call(140, new Object[]{userId, packageName});
        return (ret instanceof String) ? ((String) ret) : null;
    }
}