import matplotlib.pyplot as plt
import numpy as np

plt.rcParams["font.family"] = "serif" # 全局默认字体类型 ：衬线字体
plt.rcParams["font.serif"] = ["Times New Roman", "SimSun"]
plt.rcParams["axes.unicode_minus"] = False
plt.rcParams["font.size"] = 8 # 全局默认字体大小
plt.style.use("ggplot")

symbols = np.array([1000, 2000, 3000, 4000, 5000,
                    6000, 7000, 8000, 9000, 10000])


idx = np.arange(1, len(symbols), 2)
symbols_sub = symbols[idx]

group_spacing = 0.7
x = np.arange(len(symbols_sub)) * group_spacing
bar_width = 0.16

# TC
sent_1 = np.array([84.38, 92.20, 100.01, 107.82, 115.63,
                   123.45, 131.26, 139.07, 146.88, 154.70])
rcvd_1 = np.array([29.98, 34.86, 39.75, 44.63, 49.51,
                   54.39, 59.28, 64.16, 69.04, 73.93])
timelan_1 = np.array([278.32, 270.79, 296.55, 313.89, 331.39,
                      349.06, 370.12, 387.80, 406.47, 429.15])
timewan_1 = np.array([254.39, 270.91, 392.68, 331.70, 334.48,
                      346.60, 366.37, 382.73, 413.42, 438.84])

# TS
sent_2 = np.array([507.82, 1015.63, 1523.44, 2031.25, 2539.07,
                   3046.88, 3554.69, 4062.50, 4570.32, 5078.13])
rcvd_2 = np.array([250.98, 501.95, 752.93, 1003.91, 1254.88,
                   1505.86, 1756.84, 2007.81, 2258.79, 2509.77])
timelan_2 = np.array([871.43, 1110.14, 1343.17, 1631.30, 1910.97,
                      2093.13, 2362.36, 2770.28, 3030.45, 3294.57])
timewan_2 = np.array([854.23, 1043.35, 1307.53, 1600.76, 1956.56,
                      2300.61, 2483.54, 2576.28, 3022.94, 3205.20])

# PrimeMatch
sent_3 = np.array([765.63, 1531.25, 2296.88, 3062.50, 3828.13,
                   4593.75, 5359.38, 6125.00, 6890.63, 7656.25])
rcvd_3 = np.array([250.98, 501.95, 752.93, 1003.91, 1254.88,
                   1505.86, 1756.84, 2007.81, 2258.79, 2509.77])
timelan_3 = np.array([900.57, 1188.78, 1648.89, 2008.83, 2312.85,
                      2758.20, 3013.94, 3523.92, 3737.12, 4121.67])
timewan_3 = np.array([897.58, 1232.70, 1631.56, 2048.56, 2375.24,
                      2692.36, 3045.73, 3415.21, 3824.89, 4142.43])

methods = [
    "PrimeMatch with TC",   
    "PrimeMatch with TS",   
    "PrimeMatch",           
]

colors = ["#fdc086", "#7fc97f", "#eb3e34"]   

sent_all        = [sent_1,    sent_2,    sent_3]
rcvd_all        = [rcvd_1,    rcvd_2,    rcvd_3]
lan_runtime_all = [timelan_1, timelan_2, timelan_3]
wan_runtime_all = [timewan_1, timewan_2, timewan_3]


def plot_group(all_series, ylabel, filename):
    fig, ax = plt.subplots(figsize=(2.8, 3.0)) # 返回图对象 fig 与框架对象 ax

    fig.patch.set_alpha(0.0) # 通过背景区域对象 patch 设置透明度 
    ax.set_facecolor("none") # 背景颜色

    for spine in ax.spines.values(): # 遍历字典 ax.spines 中的四条边框对象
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
    #ax.set_xticklabels(symbols_sub)
    ax.tick_params(axis="both", labelsize=7) # both : 同时对 x 与 y轴生效，labelsize=7 刻度字体大小为 7

    ax.set_ylabel(ylabel, fontsize=8) # y 轴标题设为 ylabel， 字体大小设为 8
    ax.set_xlabel("Number of symbols", fontsize=8)

    ax.grid(axis="y", linestyle="--", color="#F0F0F0", linewidth=0.7) # axis="y" 只画水平方向网格线

    legend = ax.legend(fontsize=6, loc="upper left", frameon=True) # 创建图例对象 frameon=True 开启图例边缘边框
    frame = legend.get_frame() # 获取图例边框对象
    frame.set_facecolor("none") # 通过边框对象设置图例背景、边缘颜色、线条宽度
    frame.set_edgecolor("black") 
    frame.set_linewidth(0.8) 

    plt.tight_layout()
    plt.savefig(filename, dpi=300, bbox_inches="tight", transparent=True)
    plt.close(fig)


plot_group(lan_runtime_all, "Total Time in LAN (ms)", "lan_runtime.pdf")
plot_group(wan_runtime_all, "Total Time in WAN (ms)", "wan_runtime.pdf")
plot_group(sent_all,        "Total Sent (KB)",       "total_sent.pdf")
plot_group(rcvd_all,        "Total Rcvd (KB)",       "total_rcvd.pdf")
