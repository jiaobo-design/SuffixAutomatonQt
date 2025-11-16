#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::mainwindowClass) // 注意和 mainwindow.h 保持一致
{
    ui->setupUi(this);

    QString style = R"(
        QMainWindow {
            background-color: #f3f4f6;
        }

        #labelTitle {
            font-size: 22px;
            font-weight: 600;
            color: #111827;
        }

        #labelSubtitle {
            font-size: 12px;
            color: #6b7280;
        }

        QLabel {
            color: #111827;
            font-size: 14px;
        }

        QGroupBox {
            border: 1px solid #e5e7eb;
            border-radius: 8px;
            margin-top: 12px;
            padding-top: 10px;
            background-color: #ffffff;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 0 6px;
            color: #374151;
            font-weight: 500;
        }

        QLineEdit, QTextEdit {
            background-color: #ffffff;
            color: #111827;
            border: 1px solid #d1d5db;
            border-radius: 4px;
            padding: 3px 6px;
        }
        QTextEdit {
            background-color: #f9fafb;
            font-family: Consolas, "Courier New", monospace;
            font-size: 12px;
        }

        QPushButton {
            background-color: #ffffff;          // 白色背景
            color: #2563eb;                     // 文本改成蓝色
            border-radius: 6px;
            padding: 4px 14px;
            border: 1px solid #2563eb;          // 蓝色描边
            font-size: 13px;
        }

        QPushButton:hover {
            background-color: #eff6ff;          // 浅蓝一点的悬停效果
        }
    
        QPushButton:pressed {
            background-color: #dbeafe;          // 再深一点表示按下
        }

        QTabBar::tab {
            background: #e5e7eb;
            color: #4b5563;
            padding: 6px 14px;
            margin-right: 2px;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
        }
        QTabBar::tab:selected {
            background: #ffffff;
            color: #111827;
            font-weight: 500;
        }
        QTabWidget::pane {
            border: 1px solid #e5e7eb;
            border-radius: 8px;
            top: -1px;
            background: #ffffff;
        }
    )";
    this->setStyleSheet(style);
   
    // 底部输出框的初始提示
    ui->textEditOutput->setPlainText(
        "字符串工具箱已就绪。\n"
        "第一步：请在第一个标签页输入主字符串 S，然后点击“构建自动机”。"
    );
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ================= Tab1：基础操作 =================

// 构建自动机：使用 lineEdit_S 中的字符串 S
void MainWindow::on_btnBuild_clicked()
{
    QString qs = ui->lineEdit_S->text();
    std::string s = qs.toStdString();

    if (s.empty()) {
        ui->textEditOutput->append("[错误] 字符串 S 不能为空。");
        return;
    }

    sam.build(s);
    samBuilt = true;

    ui->textEditOutput->append(
        QString("[信息] 已根据字符串 S = \"%1\" 构建后缀自动机。").arg(qs)
    );
}

// 查询子串 P 是否出现：使用 lineEdit_P
void MainWindow::on_btnCheckSubstr_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[提示] 请先构建自动机。"
        );
        return;
    }

    QString qP = ui->lineEdit_P->text();
    std::string p = qP.toStdString();

    if (p.empty()) {
        ui->textEditOutput->append("[错误] 查询的子串 P 不能为空。");
        return;
    }

    bool ok = sam.containsSubstring(p);
    if (ok) {
        ui->textEditOutput->append(
            QString("[结果] \"%1\" 是 S 的子串。").arg(qP)
        );
    }
    else {
        ui->textEditOutput->append(
            QString("[结果] \"%1\" 不是 S 的子串。").arg(qP)
        );
    }
}

// 查询与 T 的最长公共子串：使用 lineEdit_T
void MainWindow::on_btnLCS_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[提示] 请先构建自动机。"
        );
        return;
    }

    QString qT = ui->lineEdit_T->text();
    std::string t = qT.toStdString();

    if (t.empty()) {
        ui->textEditOutput->append("[错误] 字符串 T 不能为空。");
        return;
    }

    std::string lcs = sam.longestCommonSubstringWith(t);
    if (lcs.empty()) {
        ui->textEditOutput->append(
            "[结果] S 和 T 没有公共子串。"
        );
    }
    else {
        ui->textEditOutput->append(
            QString("[结果] S 和 T 的最长公共子串是 \"%1\"，长度为 %2。")
            .arg(QString::fromStdString(lcs))
            .arg(static_cast<int>(lcs.size()))
        );
    }
}

// ================= Tab2：重复子串 =================

// 计算最长重复子串（出现次数 >= 2）
void MainWindow::on_btnLRS_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[提示] 请先构建自动机。"
        );
        return;
    }

    std::string lrs = sam.longestRepeatedSubstring();
    if (lrs.empty()) {
        ui->textEditOutput->append(
            "[结果] 字符串 S 中没有重复出现的子串。"
        );
    }
    else {
        ui->textEditOutput->append(
            QString("[结果] 最长重复子串是 \"%1\"，长度为 %2。")
            .arg(QString::fromStdString(lrs))
            .arg(static_cast<int>(lrs.size()))
        );
    }
}

// 列出若干重复子串（最小长度由 lineEdit_MinLen 决定）
void MainWindow::on_btnListRepeats_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[提示] 请先构建自动机。"
        );
        return;
    }

    int minLen = 2;
    bool ok = false;
    if (!ui->lineEdit_MinLen->text().isEmpty()) {
        minLen = ui->lineEdit_MinLen->text().toInt(&ok);
        if (!ok || minLen <= 0) minLen = 2;
    }

    auto reps = sam.listRepeatedSubstrings(minLen, 20);
    if (reps.empty()) {
        ui->textEditOutput->append(
            QString("[结果] 没有找到长度不小于 %1 的重复子串。")
            .arg(minLen)
        );
        return;
    }

    ui->textEditOutput->append(
        QString("[结果] 部分重复子串 (长度 >= %1):").arg(minLen)
    );
    for (const auto& p : reps) {
        ui->textEditOutput->append(
            QString("    \"%1\"   (出现 %2 次)")
            .arg(QString::fromStdString(p.first))
            .arg(p.second)
        );
    }
}

// ================= Tab3：后缀树 =================

// 构建简单后缀树（Trie 版），并打印所有后缀
void MainWindow::on_btnBuildTree_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[提示] 请先构建自动机。"
        );
        return;
    }

    const std::string& s = sam.originalString();
    if (s.empty()) {
        ui->textEditOutput->append("[错误] 字符串 S 不能为空。");
        return;
    }

    stree.build(s);
    std::string dump = stree.dumpAllSuffixes();

    ui->textEditOutput->append(
        QString("[信息] 已为字符串 S = \"%1\" 构建简单的后缀树 (Trie)。")
        .arg(QString::fromStdString(s))
    );
    ui->textEditOutput->append("[信息] S 的所有后缀如下 (每行一个):");
    ui->textEditOutput->append(QString::fromStdString(dump));
}