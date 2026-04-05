// ============== edit_deadline_dialog.h ==============
#ifndef EDIT_DEADLINE_DIALOG_H
#define EDIT_DEADLINE_DIALOG_H

#include <QDialog>
#include <QDateTime>

class QLineEdit;
class QDateTimeEdit;
class QPushButton;

class EditDeadlineDialog : public QDialog
{
    Q_OBJECT
public:
    explicit EditDeadlineDialog(const QString &description, const QDateTime &deadline,
                                QWidget *parent = nullptr);
    
    QString getDescription() const;
    QDateTime getDeadline() const;

private:
    QLineEdit *m_descEdit;
    QDateTimeEdit *m_dateTimeEdit;
    QPushButton *m_okBtn;
    QPushButton *m_cancelBtn;
};

#endif // EDIT_DEADLINE_DIALOG_H