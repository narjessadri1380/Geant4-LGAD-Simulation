import uproot
import numpy as np
import matplotlib.pyplot as plt
import os

# ساخت پوشه plots برای ذخیره عکس‌ها
os.makedirs("plots", exist_ok=True)

# باز کردن فایل ROOT (آدرس‌دهی نسبی استاندارد برای گیت‌هاب)
file = uproot.open("../results/output.root")

print("Objects inside ROOT file:")
print(file.keys())

# اسامی هیستوگرام‌ها
histograms = [
    "Edep",
    "Edep_Cathode",
    "Edep_Bulk",
    "Edep_Gain",
    "Edep_Npp",
    "Edep_Substrate",
    "Edep_FR4",
    "Edep_Copper",
    "Edep_Anode"
]

for hist_name in histograms:

    if hist_name not in file:
        print(f"Warning: {hist_name} not found in the root file.")
        continue

    hist = file[hist_name]
    values = hist.values()
    edges = hist.axis().edges()
    centers = 0.5 * (edges[:-1] + edges[1:])

    plt.figure(figsize=(7,5))
    plt.step(
        centers,
        values,
        where="mid",
        linewidth=2
    )

    plt.xlabel("Deposited Energy (keV)")
    plt.ylabel("Counts")
    plt.title(hist_name)
    plt.grid(True)
    plt.tight_layout()

    # ذخیره هر نمودار با اسم اختصاصی خودش
    plt.savefig(f"plots/{hist_name}.png", dpi=300)
    
    # بستن فیگور برای جلوگیری از تداخل در رسم‌های بعدی و مصرف رم
    plt.close()
    plt.show()
print("Done. All plots are saved in the 'plots' folder.")
