import matplotlib.pyplot as plt
import numpy as np

plt.rcParams["font.family"] = "serif"
plt.rcParams["font.serif"] = ["Times New Roman", "SimSun"]
plt.rcParams["axes.unicode_minus"] = False
plt.rcParams["font.size"] = 8      # 全局字体小一点
plt.style.use("ggplot")

symbols = np.array([1000, 2000, 3000, 4000, 5000,
                    6000, 7000, 8000, 9000, 10000])


idx = np.arange(1, len(symbols), 2)         
symbols_sub = symbols[idx]


group_spacing = 0.7                        
x = np.arange(len(symbols_sub)) * group_spacing
bar_width = 0.16                             


# TC
sent_1 = np.array([2.15, 4.10, 6.05, 8.01, 9.96,
                   11.91, 13.87, 15.82, 17.77, 19.73])
rcvd_1 = np.array([110.95, 118.76, 126.57, 134.38, 142.20,
                   150.01, 157.82, 165.63, 173.45, 181.26])
timelan_1 = np.array([156.40, 161.05, 164.41, 177.21, 178.78,
                      185.70, 193.87, 200.19, 208.40, 245.15])
timewan_1 = np.array([151.87, 158.93, 168.03, 191.23, 184.65,
                      185.94, 195.20, 198.86, 212.48, 227.17])

# TS
sent_2 = np.array([1.95, 3.91, 5.86, 7.81, 9.77,
                   11.72, 13.67, 15.62, 17.58, 19.53])
rcvd_2 = np.array([515.63, 1031.26, 1546.88, 2062.51, 2578.13,
                   3093.76, 3609.38, 4125.01, 4640.63, 5156.26])
timelan_2 = np.array([432.43, 496.87, 540.14, 635.54, 764.13,
                      855.21, 937.32, 1078.22, 1131.25, 1264.16])
timewan_2 = np.array([436.27, 432.85, 519.59, 633.03, 790.05,
                      840.24, 964.16, 1026.94, 1175.27, 1260.00])


# PrimeMatch 
sent_3 = np.array([1.95, 3.91, 5.86, 7.81, 9.77,
                   11.72, 13.67, 15.62, 17.58, 19.53])
rcvd_3 = np.array([1031.26, 2062.51, 3093.76, 4125.01, 5156.26,
                   6187.51, 7218.76, 8250.01, 9281.26, 10312.51])
timelan_3 = np.array([490.64, 599.04, 848.88, 1024.46, 1223.50,
                      1417.80, 1537.87, 1810.77, 1901.37, 2049.46])
timewan_3 = np.array([444.27, 632.70, 847.45, 1067.77, 1208.19,
                      1377.10, 1589.83, 1825.88, 1963.71, 2089.52])


methods = [
    "PrimeMatch with TC",   
    "PrimeMatch with TS",   
    "PrimeMatch",           
]
colors = ["#fdc086", "#7fc97f", "#eb3e34"]


lan_runtime_all = [timelan_1, timelan_2, timelan_3]
wan_runtime_all = [timewan_1, timewan_2, timewan_3]
sent_all        = [sent_1,      sent_2,      sent_3]
rcvd_all        = [rcvd_1,      rcvd_2,      rcvd_3]

def plot_group(all_series, ylabel, filename):
    fig, ax = plt.subplots(figsize=(2.8, 3.0))

    fig.patch.set_alpha(0.0)
    ax.set_facecolor("none")

    for spine in ax.spines.values():
        spine.set_visible(True)
        spine.set_edgecolor("black")
        spine.set_linewidth(0.8)

    for i, data in enumerate(all_series):
        data_sub = data[idx]
        offset = (i - 1) * bar_width
        ax.bar(x + offset, data_sub, width=bar_width,
               label=methods[i], color=colors[i],
               edgecolor="grey", linewidth=0.5)

    ax.set_xticks(x)
    ax.set_xticklabels(symbols_sub, rotation=0, ha="center")
    ax.tick_params(axis="both", labelsize=7)

    ax.set_ylabel(ylabel, fontsize=8)
    ax.set_xlabel("Number of symbols", fontsize=8)

    ax.grid(axis="y", linestyle="--", color="#F0F0F0", linewidth=0.7)

    legend = ax.legend(fontsize=6, loc="upper left", frameon=True)
    frame = legend.get_frame()
    frame.set_facecolor("none")
    frame.set_edgecolor("black")
    frame.set_linewidth(0.8)

    plt.tight_layout()
    plt.savefig(filename, dpi=300, bbox_inches="tight", transparent=True)
    plt.close(fig)

plot_group(lan_runtime_all, "Runtime in LAN (ms)", "lan_runtime.pdf")
plot_group(wan_runtime_all, "Runtime in WAN (ms)", "wan_runtime.pdf")
plot_group(sent_all,        "Total Sent (KB)",    "total_sent.pdf")
plot_group(rcvd_all,        "Total Rcvd (KB)",    "total_rcvd.pdf")
