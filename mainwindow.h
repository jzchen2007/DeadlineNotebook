// ============== mainwindow.h ==============
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "deadline_manager.h"

class QTableWidget;
class QLineEdit;
class QDateTimeEdit;
class QPushButton;
class QTimer;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddDeadline();
    void onRefreshTimer();
    void refreshTable();

private:
    void setupUI();
    QString formatRemainingTime(qint64 seconds) const;
    int calculateProgressPercentage(qint64 remainingSeconds) const;
    QColor getProgressBarColor(int percentage) const;
    
    DeadlineManager m_manager;
    QTableWidget *m_tableWidget;
    QLineEdit *m_descInput;
    QDateTimeEdit *m_dateTimeInput;
    QPushButton *m_addBtn;
    QTimer *m_refreshTimer;
};

#endif // MAINWINDOW_H