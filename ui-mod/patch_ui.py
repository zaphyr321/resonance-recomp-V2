import glob, re

def patch_game():
    cands = glob.glob("**/io/github/iamwilmar/resonanceport/Game.java", recursive=True)
    if not cands: return
    p = cands[0]
    s = open(p, encoding="utf-8").read()
    if "VirtualGamepadView" in s: return
    cb = """
        registerActivityLifecycleCallbacks(new android.app.Application.ActivityLifecycleCallbacks() {
            @Override public void onActivityCreated(android.app.Activity a, android.os.Bundle b) {}
            @Override public void onActivityStarted(android.app.Activity a) {}
            @Override public void onActivityResumed(android.app.Activity a) {
                if (a instanceof android.app.NativeActivity && a.findViewById(998877) == null) {
                    VirtualGamepadView pad = new VirtualGamepadView(a);
                    pad.setId(998877);
                    a.addContentView(pad, new android.view.ViewGroup.LayoutParams(
                        android.view.ViewGroup.LayoutParams.MATCH_PARENT,
                        android.view.ViewGroup.LayoutParams.MATCH_PARENT));
                }
            }
            @Override public void onActivityPaused(android.app.Activity a) {}
            @Override public void onActivityStopped(android.app.Activity a) {}
            @Override public void onActivitySaveInstanceState(android.app.Activity a, android.os.Bundle b) {}
            @Override public void onActivityDestroyed(android.app.Activity a) {}
        });
"""
    if re.search(r'super\.onCreate\s*\(\s*\)\s*;', s):
        s = re.sub(r'(super\.onCreate\s*\(\s*\)\s*;)', r'\1' + cb, s, count=1)
    else:
        s = s[:s.rfind("}")] + "\n    @Override public void onCreate() { super.onCreate();" + cb + "    }\n}\n"
    open(p, "w", encoding="utf-8").write(s)

def patch_setup():
    cands = glob.glob("**/io/github/iamwilmar/resonanceport/SetupActivity.java", recursive=True)
    if not cands: return
    p = cands[0]
    s = open(p, encoding="utf-8").read()
    if "DriverManager" in s: return

    helper = """
    private android.widget.TextView gpuStatusText;

    private android.graphics.drawable.GradientDrawable makeCardBg(int color, int strokeColor) {
        android.graphics.drawable.GradientDrawable gd = new android.graphics.drawable.GradientDrawable();
        gd.setColor(color);
        gd.setCornerRadius(28f);
        if (strokeColor != 0) gd.setStroke(2, strokeColor);
        return gd;
    }

    private void attachGpuDriverCard() {
        android.view.ViewGroup root = findViewById(android.R.id.content);
        if (root == null || root.getChildCount() == 0) return;
        android.view.View first = root.getChildAt(0);
        android.widget.LinearLayout target = null;
        if (first instanceof android.widget.ScrollView && ((android.widget.ScrollView) first).getChildCount() > 0) {
            android.view.View inner = ((android.widget.ScrollView) first).getChildAt(0);
            if (inner instanceof android.widget.LinearLayout) target = (android.widget.LinearLayout) inner;
        } else if (first instanceof android.widget.LinearLayout) {
            target = (android.widget.LinearLayout) first;
        }
        if (target == null || target.findViewById(887766) != null) return;

        android.widget.LinearLayout card = new android.widget.LinearLayout(this);
        card.setId(887766);
        card.setOrientation(android.widget.LinearLayout.VERTICAL);
        card.setPadding(36, 32, 36, 32);
        card.setBackground(makeCardBg(0xFF1E293B, 0xFF334155));
        android.widget.LinearLayout.LayoutParams lp = new android.widget.LinearLayout.LayoutParams(
            android.view.ViewGroup.LayoutParams.MATCH_PARENT, android.view.ViewGroup.LayoutParams.WRAP_CONTENT);
        lp.setMargins(24, 24, 24, 24);
        card.setLayoutParams(lp);

        android.widget.TextView title = new android.widget.TextView(this);
        title.setText("GPU Driver (Mali PanVK)");
        title.setTextColor(0xFFF8FAFC);
        title.setTextSize(17f);
        title.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);
        card.addView(title);

        gpuStatusText = new android.widget.TextView(this);
        gpuStatusText.setTextColor(0xFF38BDF8);
        gpuStatusText.setTextSize(13f);
        gpuStatusText.setPadding(0, 8, 0, 24);
        card.addView(gpuStatusText);
        refreshGpuStatus();

        android.widget.LinearLayout row = new android.widget.LinearLayout(this);
        row.setOrientation(android.widget.LinearLayout.HORIZONTAL);

        android.widget.Button btnSelect = new android.widget.Button(this);
        btnSelect.setText("Pilih Driver");
        btnSelect.setTextColor(0xFFFFFFFF);
        btnSelect.setBackground(makeCardBg(0xFF2563EB, 0));
        btnSelect.setOnClickListener(v -> showDriverPicker());

        android.widget.Button btnImport = new android.widget.Button(this);
        btnImport.setText("Impor ZIP");
        btnImport.setTextColor(0xFF0F172A);
        btnImport.setBackground(makeCardBg(0xFF38BDF8, 0));
        android.widget.LinearLayout.LayoutParams blp = new android.widget.LinearLayout.LayoutParams(
            0, android.view.ViewGroup.LayoutParams.WRAP_CONTENT, 1f);
        blp.setMargins(0, 0, 12, 0);
        btnSelect.setLayoutParams(blp);
        android.widget.LinearLayout.LayoutParams blp2 = new android.widget.LinearLayout.LayoutParams(
            0, android.view.ViewGroup.LayoutParams.WRAP_CONTENT, 1f);
        blp2.setMargins(12, 0, 0, 0);
        btnImport.setLayoutParams(blp2);
        btnImport.setOnClickListener(v -> {
            android.content.Intent i = new android.content.Intent(android.content.Intent.ACTION_OPEN_DOCUMENT);
            i.addCategory(android.content.Intent.CATEGORY_OPENABLE);
            i.setType("application/zip");
            startActivityForResult(i, 7744);
        });

        row.addView(btnSelect);
        row.addView(btnImport);
        card.addView(row);
        target.addView(card, 0);
    }

    private void refreshGpuStatus() {
        if (gpuStatusText == null) return;
        String sel = DriverManager.getSelected(this);
        gpuStatusText.setText("Aktif: " + ("system".equals(sel) ? "Driver Bawaan Sistem" : sel));
    }

    private void showDriverPicker() {
        java.util.List<String> drivers = DriverManager.listDrivers(this);
        java.util.List<String> labels = new java.util.ArrayList<>();
        labels.add("Driver Bawaan Sistem (Mali)");
        labels.addAll(drivers);
        String[] arr = labels.toArray(new String[0]);
        new android.app.AlertDialog.Builder(this)
            .setTitle("Pilih Driver Vulkan")
            .setItems(arr, (d, which) -> {
                DriverManager.setSelected(this, which == 0 ? "system" : drivers.get(which - 1));
                refreshGpuStatus();
            }).show();
    }

    private void handleGpuZipResult(int req, int res, android.content.Intent data) {
        if (req == 7744 && res == RESULT_OK && data != null && data.getData() != null) {
            try {
                String name = DriverManager.importZip(this, data.getData(), "panvk_custom");
                refreshGpuStatus();
                android.widget.Toast.makeText(this, "Driver terpasang: " + name, android.widget.Toast.LENGTH_SHORT).show();
            } catch (Exception e) {
                android.widget.Toast.makeText(this, "Gagal impor: " + e.getMessage(), android.widget.Toast.LENGTH_LONG).show();
            }
        }
    }
"""
    s = re.sub(r'(super\.onCreate\s*\([^;]+\);)', r'\1\n        getWindow().getDecorView().post(() -> attachGpuDriverCard());', s, count=1)
    if re.search(r'void\s+onActivityResult\s*\(', s):
        s = re.sub(r'(void\s+onActivityResult\s*\(\s*int\s+(\w+)\s*,\s*int\s+(\w+)\s*,\s*(?:android\.content\.)?Intent\s+(\w+)\s*\)\s*\{)',
                   r'\1\n        handleGpuZipResult(\2, \3, \4);', s, count=1)
    else:
        helper += """
    @Override
    protected void onActivityResult(int req, int res, android.content.Intent data) {
        super.onActivityResult(req, res, data);
        handleGpuZipResult(req, res, data);
    }
"""
    s = s[:s.rfind("}")] + helper + "\n}\n"
    open(p, "w", encoding="utf-8").write(s)

patch_game()
patch_setup()