#include "mainwindow.h"
#include "edit_deadline_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QPushButton>
#include <QProgressBar>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QLineEdit>
#include <QTimer>
#include <QMessageBox>
#include <QDebug>

// 进度条最大剩余阈值（秒），7天
static const qint64 MAX_REMAINING_SECONDS = 7 * 24 * 3600;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    
    // 定时器每30秒刷新一次
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &MainWindow::onRefreshTimer);
    m_refreshTimer->start(30000);
    
    refreshTable();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    setWindowTitle("Deadline记事本 - 高效管理你的截止日期");
    resize(1000, 600);
    
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // ========== 添加区域 ==========
    QHBoxLayout *addLayout = new QHBoxLayout;
    QLabel *descLabel = new QLabel("描述:", this);
    m_descInput = new QLineEdit(this);
    m_descInput->setPlaceholderText("例如: 提交项目报告");
    
    QLabel *timeLabel = new QLabel("截止时间:", this);
    m_dateTimeInput = new QDateTimeEdit(QDateTime::currentDateTime().addDays(1), this);
    m_dateTimeInput->setCalendarPopup(true);
    m_dateTimeInput->setDisplayFormat("yyyy-MM-dd HH:mm:ss");
    
    m_addBtn = new QPushButton("添加Deadline", this);
    connect(m_addBtn, &QPushButton::clicked, this, &MainWindow::onAddDeadline);
    
    addLayout->addWidget(descLabel);
    addLayout->addWidget(m_descInput, 2);
    addLayout->addWidget(timeLabel);
    addLayout->addWidget(m_dateTimeInput, 1);
    addLayout->addWidget(m_addBtn);
    mainLayout->addLayout(addLayout);
    
    // ========== 表格展示 ==========
    m_tableWidget = new QTableWidget(this);
    m_tableWidget->setColumnCount(5);  // 改为5列，去掉多余的最后一列
    QStringList headers = {"描述", "截止时间", "剩余时间", "进度条", "操作"};
    m_tableWidget->setHorizontalHeaderLabels(headers);
    m_tableWidget->horizontalHeader()->setStretchLastSection(true);
    m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableWidget->setColumnWidth(0, 200);
    m_tableWidget->setColumnWidth(1, 180);
    m_tableWidget->setColumnWidth(2, 150);
    m_tableWidget->setColumnWidth(3, 200);
    m_tableWidget->setColumnWidth(4, 120);
    mainLayout->addWidget(m_tableWidget);
}

void MainWindow::onAddDeadline()
{
    QString desc = m_descInput->text().trimmed();
    if (desc.isEmpty()) {
        QMessageBox::warning(this, "警告", "描述不能为空！");
        return;
    }
    
    QDateTime deadline = m_dateTimeInput->dateTime();
    if (!deadline.isValid()) {
        QMessageBox::warning(this, "警告", "截止时间无效！");
        return;
    }
    
    m_manager.addDeadline(desc, deadline);
    m_descInput->clear();
    m_dateTimeInput->setDateTime(QDateTime::currentDateTime().addDays(1));
    refreshTable();
}

void MainWindow::onRefreshTimer()
{
    refreshTable();
}

QString MainWindow::formatRemainingTime(qint64 seconds) const
{
    if (seconds < 0) {
        qint64 past = -seconds;
        int days = past / 86400;
        int hours = (past % 86400) / 3600;
        int mins = (past % 3600) / 60;
        if (days > 0)
            return QString("已过期 %1天%2小时").arg(days).arg(hours);
        else if (hours > 0)
            return QString("已过期 %1小时%2分").arg(hours).arg(mins);
        else
            return QString("已过期 %1分钟").arg(qMax(1, mins));
    } else {
        int days = seconds / 86400;
        int hours = (seconds % 86400) / 3600;
        int mins = (seconds % 3600) / 60;
        if (days > 0)
            return QString("剩余 %1天 %2小时").arg(days).arg(hours);
        else if (hours > 0)
            return QString("剩余 %1小时 %2分").arg(hours).arg(mins);
        else
            return QString("剩余 %1分钟").arg(qMax(1, mins));
    }
}

int MainWindow::calculateProgressPercentage(qint64 remainingSeconds) const
{
    if (remainingSeconds <= 0) return 0;
    if (remainingSeconds >= MAX_REMAINING_SECONDS) return 100;
    return static_cast<int>((remainingSeconds * 100) / MAX_REMAINING_SECONDS);
}

QColor MainWindow::getProgressBarColor(int percentage) const
{
    if (percentage <= 20) return Qt::red;
    if (percentage <= 50) return QColor(255, 165, 0);
    return QColor(0, 180, 0);
}

void MainWindow::refreshTable()
{
    QDateTime now = QDateTime::currentDateTime();
    QList<Deadline> sortedList = m_manager.getSortedDeadlines(now);
    
    m_tableWidget->clearContents();
    m_tableWidget->setRowCount(sortedList.size());
    
    for (int row = 0; row < sortedList.size(); ++row) {
        const Deadline &d = sortedList[row];
        qint64 remainSecs = now.secsTo(d.deadlineDateTime);
        QString remainText = formatRemainingTime(remainSecs);
        int progressPercent = calculateProgressPercentage(remainSecs);
        QColor progressColor = getProgressBarColor(progressPercent);
        
        // 描述
        QTableWidgetItem *descItem = new QTableWidgetItem(d.description);
        m_tableWidget->setItem(row, 0, descItem);
        
        // 截止时间
        QString dtStr = d.deadlineDateTime.toString("yyyy-MM-dd HH:mm:ss");
        QTableWidgetItem *dtItem = new QTableWidgetItem(dtStr);
        m_tableWidget->setItem(row, 1, dtItem);
        
        // 剩余时间文本
        QTableWidgetItem *remainItem = new QTableWidgetItem(remainText);
        if (remainSecs < 0) {
            remainItem->setForeground(Qt::red);
        } else if (remainSecs < 3600 * 24) {
            remainItem->setForeground(Qt::red);
        } else if (remainSecs < 3600 * 24 * 3) {
            remainItem->setForeground(QColor(255, 165, 0));
        }
        m_tableWidget->setItem(row, 2, remainItem);
        
        // 进度条控件
        QProgressBar *progressBar = new QProgressBar();
        progressBar->setRange(0, 100);
        progressBar->setValue(progressPercent);
        progressBar->setFormat(QString("%1%").arg(progressPercent));
        QString styleSheet = QString("QProgressBar::chunk { background-color: %1; }").arg(progressColor.name());
        progressBar->setStyleSheet(styleSheet);
        if (remainSecs < 0) {
            progressBar->setStyleSheet("QProgressBar::chunk { background-color: gray; }");
            progressBar->setFormat("已过期");
        }
        m_tableWidget->setCellWidget(row, 3, progressBar);
        
        // 操作按钮
        QWidget *btnWidget = new QWidget();
        QHBoxLayout *btnLayout = new QHBoxLayout(btnWidget);
        btnLayout->setContentsMargins(2, 2, 2, 2);
        btnLayout->setSpacing(5);
        
        QPushButton *completeBtn = new QPushButton("✓ 完成");
        completeBtn->setFixedHeight(28);
        completeBtn->setStyleSheet("QPushButton { background-color: #5cb85c; color: white; border-radius: 4px; }");
        
        QPushButton *editBtn = new QPushButton("✎ 编辑");
        editBtn->setFixedHeight(28);
        editBtn->setStyleSheet("QPushButton { background-color: #f0ad4e; color: white; border-radius: 4px; }");
        
        btnLayout->addWidget(completeBtn);
        btnLayout->addWidget(editBtn);
        btnLayout->addStretch();
        m_tableWidget->setCellWidget(row, 4, btnWidget);
        
        // 绑定完成按钮
        QString deadlineId = d.id;
        connect(completeBtn, &QPushButton::clicked, this, [this, deadlineId]() {
            if (m_manager.removeDeadline(deadlineId)) {
                refreshTable();
            } else {
                QMessageBox::warning(this, "错误", "删除失败！");
            }
        });
        
        // 绑定编辑按钮
        connect(editBtn, &QPushButton::clicked, this, [this, deadlineId, &d]() {
            EditDeadlineDialog dialog(d.description, d.deadlineDateTime, this);
            if (dialog.exec() == QDialog::Accepted) {
                QString newDesc = dialog.getDescription();
                QDateTime newDt = dialog.getDeadline();
                if (!newDesc.isEmpty() && newDt.isValid()) {
                    if (m_manager.updateDeadline(deadlineId, newDesc, newDt)) {
                        refreshTable();
                    } else {
                        QMessageBox::warning(this, "错误", "更新失败！");
                    }
                } else {
                    QMessageBox::warning(this, "警告", "描述不能为空或时间无效！");
                }
            }
        });
    }
    
    m_tableWidget->resizeRowsToContents();
    m_tableWidget->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
}