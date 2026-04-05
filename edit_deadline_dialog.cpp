// ============== edit_deadline_dialog.cpp ==============
#include "edit_deadline_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QDateTimeEdit>
#include <QPushButton>

EditDeadlineDialog::EditDeadlineDialog(const QString &description, const QDateTime &deadline, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("编辑Deadline");
    setModal(true);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 描述
    QHBoxLayout *descLayout = new QHBoxLayout;
    QLabel *descLabel = new QLabel("描述:", this);
    m_descEdit = new QLineEdit(description, this);
    descLayout->addWidget(descLabel);
    descLayout->addWidget(m_descEdit);
    mainLayout->addLayout(descLayout);
    
    // 截止日期时间
    QHBoxLayout *dtLayout = new QHBoxLayout;
    QLabel *dtLabel = new QLabel("截止时间:", this);
    m_dateTimeEdit = new QDateTimeEdit(deadline, this);
    m_dateTimeEdit->setCalendarPopup(true);
    m_dateTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm:ss");
    dtLayout->addWidget(dtLabel);
    dtLayout->addWidget(m_dateTimeEdit);
    mainLayout->addLayout(dtLayout);
    
    // 按钮
    QHBoxLayout *btnLayout = new QHBoxLayout;
    m_okBtn = new QPushButton("确定", this);
    m_cancelBtn = new QPushButton("取消", this);
    btnLayout->addStretch();
    btnLayout->addWidget(m_okBtn);
    btnLayout->addWidget(m_cancelBtn);
    mainLayout->addLayout(btnLayout);
    
    connect(m_okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    
    setMinimumWidth(400);
}

QString EditDeadlineDialog::getDescription() const
{
    return m_descEdit->text();
}

QDateTime EditDeadlineDialog::getDeadline() const
{
    return m_dateTimeEdit->dateTime();
}