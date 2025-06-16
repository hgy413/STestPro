package com.aimline.pro.emu;

import android.content.Context;
import android.text.TextUtils;

import com.aimline.pro.helper.utils.VLog;

import java.io.File;

import static com.aimline.pro.client.ProNEngine.detect;

public class EmuCheckUtil {
    private static final String TAG = "ECT";
    public static boolean isEmulator(Context context) {
        return mayOnEmulator(context) || detect();
    }

    public static boolean mayOnEmulator(Context context) {
        return mayOnEmulatorViaQEMU(context)
                || isEmulatorViaBuild(context)
                || isEmulatorFromAbi()
                || isEmulatorFromCpu();
    }

    //  qemu模拟器特征
    public static boolean mayOnEmulatorViaQEMU(Context context) {
        String qemu = PropertiesGet.getString("ro.kernel.qemu");
        return "1".equals(qemu);
    }

    public static boolean isEmulatorViaBuild(Context context) {

        if (!TextUtils.isEmpty(PropertiesGet.getString("ro.product.model"))
                && PropertiesGet.getString("ro.product.model").toLowerCase().contains("sdk")) {
            return true;
        }

        /**
         * ro.product.manufacturer likes unknown
         */
        if (!TextUtils.isEmpty(PropertiesGet.getString("ro.product.manufacturer"))
                && PropertiesGet.getString("ro.product.manufacture").toLowerCase().contains("unknown")) {
            return true;
        }

        /**
         * ro.product.device likes generic
         */
        if (!TextUtils.isEmpty(PropertiesGet.getString("ro.product.device"))
                && PropertiesGet.getString("ro.product.device").toLowerCase().contains("generic")) {
            return true;
        }

        return false;
    }

    private static boolean isEmulatorFromAbi() {

        String abi= PropertiesGet.getString("ro.product.cpu.abi");

        return !TextUtils.isEmpty(abi) && abi.contains("x86");
    }

    // 查杀比较严格，放在最后，直接pass x86
    private static boolean isEmulatorFromCpu() {
        ShellAdbUtils.CommandResult commandResult = ShellAdbUtils.execCommand("cat /proc/cpuinfo", false);
        String cpuInfo = commandResult == null ? "" : commandResult.successMsg;
        return !TextUtils.isEmpty(cpuInfo) && ((cpuInfo.toLowerCase().contains("intel") || cpuInfo.toLowerCase().contains("amd")));
    }

    // https://github.com/lamster2018/EasyProtector
    public static boolean isRoot() {
        int secureProp = getroSecureProp();
        //eng/userdebug版本，自带root权限
        if (secureProp == 0) {
            return true;
        }
        else {
            return isSUExist();//user版本，继续查su文件
        }
    }

    public static int getroSecureProp() {
        int secureProp;
        String roSecureObj = PropertiesGet.getString("ro.secure");
        if (roSecureObj == null) {
            secureProp = 1;
        } else {
            if ("0".equals(roSecureObj)) {
                secureProp = 0;
            } else {
                secureProp = 1;
            }
        }
        return secureProp;
    }

    private static boolean isSUExist() {
        File file = null;
        String[] paths = {"/sbin/su",
                "/system/bin/su",
                "/system/xbin/su",
                "/data/local/xbin/su",
                "/data/local/bin/su",
                "/system/sd/xbin/su",
                "/system/bin/failsafe/su",
                "/data/local/su"};
        for (String path : paths) {
            file = new File(path);
            if (file.exists()) {
                return true;
            }
        }
        return false;
    }
}
