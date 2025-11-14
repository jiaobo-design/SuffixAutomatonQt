#include "mainwindow.h"
#include "ui_mainwindow.h"   // 由 .ui 自动生成，千万不要删

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::mainwindowClass) // 注意和 mainwindow.h 保持一致
{
    ui->setupUi(this);

    QString style = R"(
    QMainWindow {
        background-color: #f3f4f6;          /* 整体浅灰背景 */
    }
    QLabel {
        color: #111827;
        font-size: 14px;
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
    }
    QPushButton {
        background-color: #2563eb;
        color: white;
        border-radius: 6px;
        padding: 4px 14px;
        border: none;
        font-size: 13px;
    }
    QPushButton:hover {
        background-color: #1d4ed8;
    }
    QPushButton:pressed {
        background-color: #1e40af;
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
    // ========== 美化结束 ==========

    // 底部输出框的初始提示（全英文，防止乱码）
    ui->textEditOutput->setPlainText(
        "String Toolkit Ready.\n"
        "Step 1: Input S in the first tab and click \"Build Automaton\"."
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
        ui->textEditOutput->append("[Error] S is empty.");
        return;
    }

    sam.build(s);
    samBuilt = true;

    ui->textEditOutput->append(
        QString("[Info] Suffix automaton built from S = \"%1\".").arg(qs)
    );
}

// 查询子串 P 是否出现：使用 lineEdit_P
void MainWindow::on_btnCheckSubstr_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[Hint] Please build automaton from S first."
        );
        return;
    }

    QString qP = ui->lineEdit_P->text();
    std::string p = qP.toStdString();

    if (p.empty()) {
        ui->textEditOutput->append("[Error] substring P is empty.");
        return;
    }

    bool ok = sam.containsSubstring(p);
    if (ok) {
        ui->textEditOutput->append(
            QString("[Result] \"%1\" IS a substring of S.").arg(qP)
        );
    }
    else {
        ui->textEditOutput->append(
            QString("[Result] \"%1\" is NOT a substring of S.").arg(qP)
        );
    }
}

// 查询与 T 的最长公共子串：使用 lineEdit_T
void MainWindow::on_btnLCS_clicked()
{
    if (!samBuilt) {
        ui->textEditOutput->append(
            "[Hint] Please build automaton from S first."
        );
        return;
    }

    QString qT = ui->lineEdit_T->text();
    std::string t = qT.toStdString();

    if (t.empty()) {
        ui->textEditOutput->append("[Error] string T is empty.");
        return;
    }

    std::string lcs = sam.longestCommonSubstringWith(t);
    if (lcs.empty()) {
        ui->textEditOutput->append(
            "[Result] LCS(S, T) is empty. No common substring."
        );
    }
    else {
        ui->textEditOutput->append(
            QString("[Result] LCS(S, T) = \"%1\", length = %2.")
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
            "[Hint] Please build automaton from S first."
        );
        return;
    }

    std::string lrs = sam.longestRepeatedSubstring();
    if (lrs.empty()) {
        ui->textEditOutput->append(
            "[Result] No repeated substring exists in S."
        );
    }
    else {
        ui->textEditOutput->append(
            QString("[Result] Longest repeated substring = \"%1\", length = %2.")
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
            "[Hint] Please build automaton from S first."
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
            QString("[Result] No repeated substring with length >= %1.")
            .arg(minLen)
        );
        return;
    }

    ui->textEditOutput->append(
        QString("[Result] Some repeated substrings (len >= %1):").arg(minLen)
    );
    for (const auto& p : reps) {
        ui->textEditOutput->append(
            QString("    \"%1\"   (occurs %2 times)")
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
            "[Hint] Please build automaton from S first."
        );
        return;
    }

    const std::string& s = sam.originalString();
    if (s.empty()) {
        ui->textEditOutput->append("[Error] S is empty.");
        return;
    }

    stree.build(s);
    std::string dump = stree.dumpAllSuffixes();

    ui->textEditOutput->append(
        QString("[Info] Simple suffix tree (trie) built for S = \"%1\".")
        .arg(QString::fromStdString(s))
    );
    ui->textEditOutput->append("[Info] All suffixes (one per line):");
    ui->textEditOutput->append(QString::fromStdString(dump));
}
