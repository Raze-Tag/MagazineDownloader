#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// ==================== 配置区 ====================
#define MAX_MAGAZINES 5                       // 最多显示几个杂志

// 今天的外刊列表（GitHub 直链 + freemagazines.top 示例）
typedef struct {
    char name[100];
    char url[400];
    char filename[100];
} Magazine;

Magazine todays_magazines[MAX_MAGAZINES] = {
    {"经济学人 The Economist (2026.03.07) - GitHub",
     "https://raw.githubusercontent.com/hehonghui/awesome-english-ebooks/master/01_economist/te_2026.03.07/TheEconomist.2026.03.07.pdf",
     "TheEconomist_2026.03.07.pdf"},

    {"纽约客 The New Yorker (2026.03.09) - GitHub",
     "https://raw.githubusercontent.com/hehonghui/awesome-english-ebooks/master/02_new_yorker/2026.03.09/new_yorker.2026.03.09.pdf",
     "NewYorker_2026.03.09.pdf"},

    // freemagazines.top 示例（limewire 真实链接）
    {"EVO UK Issue 344 (April 2026) - freemagazines.top",
     "https://limewire.com/d/qMI9q",
     "EVO_UK_344.pdf"},

    {"待添加：更多外刊", "", ""},
    {"待添加：更多外刊", "", ""}
};

// ====================== 主程序 ======================
int main() {
    printf("=== 外刊下载器 C 核心逻辑 v0.4 ===\n");
    printf("支持运行时输入下载目录 + 自动创建文件夹！\n\n");

    // 1. 让用户输入下载目录（不用改代码了！）
    char DOWNLOAD_DIR[300] = "E:\\Magazines";   // 默认目录
    printf("请输入下载目录路径（默认 E:\\Magazines，直接回车使用默认）：");
    char input[300];
    fgets(input, sizeof(input), stdin);         // 读取整行（支持空格）
    if (strlen(input) > 1) {                    // 用户输入了内容
        input[strcspn(input, "\n")] = 0;        // 去掉换行符
        strcpy(DOWNLOAD_DIR, input);
    }
    printf("✅ 下载目录设置为：%s\n", DOWNLOAD_DIR);

    // 2. 自动创建文件夹（Windows 命令）
    char mkdir_cmd[600];
    snprintf(mkdir_cmd, sizeof(mkdir_cmd),
             "if not exist \"%s\" mkdir \"%s\"", DOWNLOAD_DIR, DOWNLOAD_DIR);
    system(mkdir_cmd);                          // 执行 mkdir
    printf("📁 文件夹已自动创建/确认存在！\n\n");

    // 3. 显示今天日期 + 杂志列表
    time_t now = time(NULL);
    struct tm *today = localtime(&now);
    char date_str[20];
    strftime(date_str, sizeof(date_str), "%Y-%m-%d", today);
    printf("今天日期：%s\n\n", date_str);

    for (int i = 0; i < MAX_MAGAZINES; i++) {
        if (strlen(todays_magazines[i].url) > 0) {
            printf("%d. %s\n   下载地址：%s\n\n", i+1, todays_magazines[i].name, todays_magazines[i].url);
        }
    }

    printf("请输入序号（1-5），输入 0 退出：");
    int choice;
    scanf("%d", &choice);
    getchar();  // 吃掉换行符

    if (choice == 0 || choice < 1 || choice > MAX_MAGAZINES || strlen(todays_magazines[choice-1].url) == 0) {
        printf("已退出。\n");
        return 0;
    }

    Magazine selected = todays_magazines[choice-1];
    char cmd[1000];
    // 升级版 curl：进度条 + 断点续传 + 自动重试 + 跟随重定向
    snprintf(cmd, sizeof(cmd),
             "curl -# -L --connect-timeout 10 --retry 3 -C - \"%s\" -o \"%s\\%s\"",
             selected.url, DOWNLOAD_DIR, selected.filename);

    printf("\n🚀 开始下载：%s\n保存到：%s\\%s\n（进度条实时显示，按 Ctrl+C 可中断）\n",
           selected.name, DOWNLOAD_DIR, selected.filename);

    int result = system(cmd);

    if (result == 0) {
        printf("✅ 下载完成！文件在：%s\\%s\n", DOWNLOAD_DIR, selected.filename);
    } else {
        printf("❌ 下载失败（网络波动），重启程序输入相同序号即可续传！\n");
    }

    printf("\n按任意键退出...");
    getchar();
    return 0;
}