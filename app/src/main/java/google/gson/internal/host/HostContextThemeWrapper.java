package google.gson.internal.host;

import android.content.res.AssetManager;
import android.content.res.Resources;
import android.view.ContextThemeWrapper;

public class HostContextThemeWrapper extends ContextThemeWrapper {

    public HostContextThemeWrapper() {
        super(HostHelper.getHostAppContext(), 0);
    }

    @Override
    public Resources getResources() {
        return HostResource.get();
    }

    @Override
    public AssetManager getAssets() {
        return getResources().getAssets();
    }
}
