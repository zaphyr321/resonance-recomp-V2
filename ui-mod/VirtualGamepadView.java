package io.github.iamwilmar.resonanceport;

import android.app.Activity;
import android.content.Context;
import android.graphics.*;
import android.os.SystemClock;
import android.view.*;
import java.util.*;

public class VirtualGamepadView extends View {
    private static class Btn {
        final String label;
        final int keyCode;
        final float rx, ry, rr;
        boolean pressed = false;
        int pointerId = -1;
        Btn(String l, int k, float x, float y, float r) {
            label = l; keyCode = k; rx = x; ry = y; rr = r;
        }
    }

    private final List<Btn> buttons = new ArrayList<>();
    private final Paint pBg = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint pStroke = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint pText = new Paint(Paint.ANTI_ALIAS_FLAG);
    private boolean visible = false;

    private float lx = 0f, ly = 0f;
    private int stickPtr = -1;

    public VirtualGamepadView(Context ctx) {
        super(ctx);
        pStroke.setStyle(Paint.Style.STROKE);
        pStroke.setStrokeWidth(3f);
        pText.setColor(0xEEFFFFFF);
        pText.setTextAlign(Paint.Align.CENTER);
        pText.setTypeface(Typeface.DEFAULT_BOLD);

        // Tombol Bahu (L, ZL, R, ZR)
        buttons.add(new Btn("ZL", KeyEvent.KEYCODE_BUTTON_L2, 0.08f, 0.14f, 0.045f));
        buttons.add(new Btn("L",  KeyEvent.KEYCODE_BUTTON_L1, 0.18f, 0.14f, 0.045f));
        buttons.add(new Btn("R",  KeyEvent.KEYCODE_BUTTON_R1, 0.82f, 0.14f, 0.045f));
        buttons.add(new Btn("ZR", KeyEvent.KEYCODE_BUTTON_R2, 0.92f, 0.14f, 0.045f));

        // Tombol Sistem (-, +, Toggle UI)
        buttons.add(new Btn("-", KeyEvent.KEYCODE_BUTTON_SELECT, 0.42f, 0.10f, 0.032f));
        buttons.add(new Btn("+", KeyEvent.KEYCODE_BUTTON_START,  0.58f, 0.10f, 0.032f));
        buttons.add(new Btn("PAD", -999, 0.50f, 0.08f, 0.028f));

        // D-Pad Kiri Atas
        buttons.add(new Btn("▲", KeyEvent.KEYCODE_DPAD_UP,    0.13f, 0.34f, 0.038f));
        buttons.add(new Btn("▼", KeyEvent.KEYCODE_DPAD_DOWN,  0.13f, 0.52f, 0.038f));
        buttons.add(new Btn("◀", KeyEvent.KEYCODE_DPAD_LEFT,  0.06f, 0.43f, 0.038f));
        buttons.add(new Btn("▶", KeyEvent.KEYCODE_DPAD_RIGHT, 0.20f, 0.43f, 0.038f));

        // Tombol Aksi Switch (X, A, B, Y)
        buttons.add(new Btn("X", KeyEvent.KEYCODE_BUTTON_X, 0.87f, 0.54f, 0.044f));
        buttons.add(new Btn("A", KeyEvent.KEYCODE_BUTTON_A, 0.94f, 0.67f, 0.044f));
        buttons.add(new Btn("B", KeyEvent.KEYCODE_BUTTON_B, 0.87f, 0.80f, 0.044f));
        buttons.add(new Btn("Y", KeyEvent.KEYCODE_BUTTON_Y, 0.80f, 0.67f, 0.044f));
    }

    @Override
    protected void onDraw(Canvas c) {
        int w = getWidth(), h = getHeight();
        if (w == 0 || h == 0) return;

        for (Btn b : buttons) {
            if (!visible && b.keyCode != -999) continue;
            float cx = b.rx * w, cy = b.ry * h, rad = b.rr * Math.max(w, h);
            pBg.setColor(b.pressed ? 0x8838BDF8 : 0x380F172A);
            pStroke.setColor(b.pressed ? 0xFF38BDF8 : 0x6694A3B8);
            c.drawCircle(cx, cy, rad, pBg);
            c.drawCircle(cx, cy, rad, pStroke);
            pText.setTextSize(rad * 0.72f);
            c.drawText(b.label, cx, cy - ((pText.descent() + pText.ascent()) / 2f), pText);
        }

        if (visible) {
            float sx = 0.14f * w, sy = 0.76f * h, srad = 0.075f * Math.max(w, h);
            pBg.setColor(0x280F172A);
            pStroke.setColor(0x5594A3B8);
            c.drawCircle(sx, sy, srad, pBg);
            c.drawCircle(sx, sy, srad, pStroke);

            pBg.setColor(stickPtr != -1 ? 0x9938BDF8 : 0x66CBD5E1);
            c.drawCircle(sx + lx * srad * 0.65f, sy + ly * srad * 0.65f, srad * 0.42f, pBg);
        }
    }

    private void dispatchKey(int code, boolean down) {
        if (code == -999) {
            if (down) visible = !visible;
            return;
        }
        Activity act = (Activity) getContext();
        long now = SystemClock.uptimeMillis();
        KeyEvent ev = new KeyEvent(now, now, down ? KeyEvent.ACTION_DOWN : KeyEvent.ACTION_UP, code, 0, 0, -1, 0, KeyEvent.FLAG_FROM_SYSTEM, InputDevice.SOURCE_GAMEPAD);
        act.dispatchKeyEvent(ev);
    }

    private void dispatchAxis(float x, float y) {
        Activity act = (Activity) getContext();
        long now = SystemClock.uptimeMillis();
        MotionEvent.PointerProperties[] pp = { new MotionEvent.PointerProperties() };
        pp[0].id = 0; pp[0].toolType = MotionEvent.TOOL_TYPE_UNKNOWN;
        MotionEvent.PointerCoords[] pc = { new MotionEvent.PointerCoords() };
        pc[0].setAxisValue(MotionEvent.AXIS_X, x);
        pc[0].setAxisValue(MotionEvent.AXIS_Y, y);
        MotionEvent ev = MotionEvent.obtain(now, now, MotionEvent.ACTION_MOVE, 1, pp, pc, 0, 0, 1f, 1f, 0, 0, InputDevice.SOURCE_JOYSTICK, 0);
        act.dispatchGenericMotionEvent(ev);
        ev.recycle();
    }

    @Override
    public boolean onTouchEvent(MotionEvent e) {
        int w = getWidth(), h = getHeight();
        int idx = e.getActionIndex();
        int pid = e.getPointerId(idx);
        int act = e.getActionMasked();
        boolean handled = false;

        float sx = 0.14f * w, sy = 0.76f * h, srad = 0.085f * Math.max(w, h);

        if (act == MotionEvent.ACTION_DOWN || act == MotionEvent.ACTION_POINTER_DOWN) {
            float tx = e.getX(idx), ty = e.getY(idx);
            for (Btn b : buttons) {
                if (!visible && b.keyCode != -999) continue;
                float cx = b.rx * w, cy = b.ry * h, rad = b.rr * Math.max(w, h) * 1.25f;
                if (Math.hypot(tx - cx, ty - cy) <= rad) {
                    b.pressed = true; b.pointerId = pid;
                    dispatchKey(b.keyCode, true);
                    handled = true;
                }
            }
            if (visible && !handled && stickPtr == -1 && Math.hypot(tx - sx, ty - sy) <= srad * 1.4f) {
                stickPtr = pid;
                lx = Math.max(-1f, Math.min(1f, (tx - sx) / srad));
                ly = Math.max(-1f, Math.min(1f, (ty - sy) / srad));
                dispatchAxis(lx, ly);
                handled = true;
            }
        } else if (act == MotionEvent.ACTION_MOVE) {
            for (int i = 0; i < e.getPointerCount(); i++) {
                if (e.getPointerId(i) == stickPtr) {
                    lx = Math.max(-1f, Math.min(1f, (e.getX(i) - sx) / srad));
                    ly = Math.max(-1f, Math.min(1f, (e.getY(i) - sy) / srad));
                    dispatchAxis(lx, ly);
                    handled = true;
                }
            }
        } else if (act == MotionEvent.ACTION_UP || act == MotionEvent.ACTION_POINTER_UP || act == MotionEvent.ACTION_CANCEL) {
            for (Btn b : buttons) {
                if (b.pointerId == pid) {
                    b.pressed = false; b.pointerId = -1;
                    dispatchKey(b.keyCode, false);
                    handled = true;
                }
            }
            if (stickPtr == pid) {
                stickPtr = -1; lx = 0f; ly = 0f;
                dispatchAxis(0f, 0f);
                handled = true;
            }
        }
        if (handled) invalidate();
        return handled || super.onTouchEvent(e);
    }
}
