package android.content.pm;

import android.content.ComponentName;
import android.content.Intent;
import android.os.RemoteException;

public interface IPackageManager {
    String[] getPackagesForUid(int uid) throws RemoteException;

    PackageInfo getPackageInfo(String packageName, int flags, int userId) throws RemoteException;
    PackageInfo getPackageInfo(String packageName, long flags, int userId) throws RemoteException;

    ApplicationInfo getApplicationInfo(String packageName, int flags, int userId) throws RemoteException;
    ApplicationInfo getApplicationInfo(String packageName, long flags, int userId) throws RemoteException;

    ServiceInfo getServiceInfo(ComponentName className, int flags, int userId) throws RemoteException;
    ServiceInfo getServiceInfo(ComponentName className, long flags, int userId) throws RemoteException;

    ResolveInfo resolveIntent(Intent intent, String resolvedType, int flags, int userId) throws RemoteException;
    ResolveInfo resolveIntent(Intent intent, String resolvedType, long flags, int userId) throws RemoteException;

    ProviderInfo resolveContentProvider(String name, int flags, int userId) throws RemoteException;
    ProviderInfo resolveContentProvider(String name, long flags, int userId) throws RemoteException;

    int checkPermission(String permName, String pkgName, int userId) throws RemoteException;

}
