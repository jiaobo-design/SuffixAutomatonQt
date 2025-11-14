#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "suffixautomaton.h"
#include "suffixtree.h"

// 注意：这里用的是你 .ui 里生成的类名 mainwindowClass
// 如果以后你把 <class> 改成了别的名字，要一起改。
QT_BEGIN_NAMESPACE
namespace Ui { class mainwindowClass; }
QT_END_NAMESPACE

// ========================================
// 主窗口类：
//  - Tab1：构建 SAM、子串匹配、最长公共子串
//  - Tab2：最长重复子串 + 列出重复子串
//  - Tab3：构建简单后缀树并打印所有后缀
// ========================================
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    // Tab1 基础操作
    void on_btnBuild_clicked();
    void on_btnCheckSubstr_clicked();
    void on_btnLCS_clicked();

    // Tab2 重复子串
    void on_btnLRS_clicked();
    void on_btnListRepeats_clicked();

    // Tab3 后缀树
    void on_btnBuildTree_clicked();

private:
    Ui::mainwindowClass* ui;

    SuffixAutomaton sam; // 后缀自动机
    SuffixTree stree;    // 简单后缀树
    bool samBuilt = false; // 是否已经根据 S 构建过自动机
};

#endif // MAINWINDOW_H
