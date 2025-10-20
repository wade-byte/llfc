#ifndef VAILDATOR_H
#define VAILDATOR_H

#include <QWidget>
#include <QString>
#include <QSet>

class QLineEdit;
class QLabel;
class QTimer;
// ----------------------用户名验证类-----------------------------------
class UsernameValidator : public QObject {
    Q_OBJECT

    struct Result {
        bool ok;
        QString normalized;
        QString error;
    };

    const static QSet<QString> reserved_names;
    const int MAX_NAME_LEN = 32;
    const int MIN_NAME_LEN = 2;


public:
    UsernameValidator(QLineEdit* usernameedit, QLabel* showlabel, QObject* parent = nullptr);


public slots:
    void delayValidate();
    void doValidate();


private:
    Result validate(const QString& input);
    Result check1(const QString& inputname);
    Result check2(const QString& inputname);
    Result check3(const QString& inputname);
    Result check4(const QString& inputname);

private:
    QLineEdit* user_name_edit = nullptr; // 外部获取
    QLabel* show_label = nullptr; // 外部获取
    QTimer* delay_time = nullptr; // 自己持有
};

















#endif
