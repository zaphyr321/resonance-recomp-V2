package io.github.iamwilmar.resonanceport;

import android.app.Activity;
import android.app.Application;
import android.app.NativeActivity;
import android.os.Bundle;
import android.view.ViewGroup;

public class ResonanceApp extends Application {
    @Override
    public void onCreate() {
        super.onCreate();
        registerActivityLifecycleCallbacks(new ActivityLifecycleCallbacks() {
            @Override public void onActivityCreated(Activity a, Bundle b) {}
            @Override public void onActivityStarted(Activity a) {}
            @Override public void onActivityResumed(Activity a) {
                if (!(a instanceof SetupActivity) && a.findViewById(998877) == null) {
                    VirtualGamepadView pad = new VirtualGamepadView(a);
                    pad.setId(998877);
                    a.addContentView(pad, new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                }
            }
            @Override public void onActivityPaused(Activity a) {}
            @Override public void onActivityStopped(Activity a) {}
            @Override public void onActivitySaveInstanceState(Activity a, Bundle b) {}
            @Override public void onActivityDestroyed(Activity a) {}
        });
    }
}