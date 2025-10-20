#include "validator.h"
#include <QTimer>
#include <QLineEdit>
#include <QLabel>

const QSet<QString> UsernameValidator::reserved_names = {
    "admin","root","system","null","undefined","test","guest",
    "api","www","mail","smtp","ftp","ssh","status","support",
    "login","logout","signup","register","settings","profile",
    "user","users","owner","operator"
};



UsernameValidator::UsernameValidator(QLineEdit* usernameedit, QLabel* showlabel, QObject* parent)
    : QObject(parent)
{
    show_label = showlabel;
    user_name_edit = usernameedit;
    delay_time = new QTimer(this);
    delay_time->setSingleShot(false);
    delay_time->setInterval(300);
    connect(delay_time, &QTimer::timeout, this, &UsernameValidator::doValidate);
};



// 检查1：
    // 1.分隔符包括 QSet<QChar> illegal_char{'.', '_', '-'};
    // 2.不能以分隔符开头 or 结尾
    // 3.不能出现连续分隔符
UsernameValidator::Result UsernameValidator::check1(const QString& inputname) {
    QSet<QChar> illegal_char{'.', '_', '-'};
    // 检查开头和结尾
    if (illegal_char.contains(inputname[0])) {
        return Result{
            .ok = false,
            .error = "Cannot start with . _ -"
        };
    };
    if (illegal_char.contains(inputname.back())) {
        return Result{
            .ok = false,
            .error = "Cannot end with . _ -"
        };
    };
    // 检查连续分隔符
    for (int i = 0; i < inputname.length() - 1; i++) {
        if (illegal_char.contains(inputname[i]) &&
            illegal_char.contains(inputname[i + 1])) {
            return Result{
                .ok = false,
                .error = "Cannot have consecutive . _ - characters"
            };
        }
    }
    return Result{
        .ok = true,
        .error = ""
    };
};

// 检查2：至少包含一个字母
UsernameValidator::Result UsernameValidator::check2(const QString& inputname) {
    for(int i = 0; i < inputname.length(); ++i) {
        if(inputname[i].isLetter()) {
            return Result {
                .ok = true
            };
        };
    };
    return Result {
        .ok = false,
        .error = "Must contain at least one letter"

    };
};

// 检查3：不能包含任何空白字符
UsernameValidator::Result UsernameValidator::check3(const QString& inputname) {
    for(int i = 0; i < inputname.length(); ++i) {
        if(inputname[i].isSpace()) {
            return Result {
                .ok = false,
                .error = "Cannot contain whitespace characters"


            };
        };
    };
    return Result {
        .ok = true
    };
};

// 检查4
// 检查数据库，查询是否被占用

UsernameValidator::Result UsernameValidator::validate(const QString& input) {
    if(input.isEmpty() == true) {
        // 名字为空
        return Result{
            .ok = false,
            .error = "name is empty"
        };
    };

    const QString trimmed_name = input.normalized(QString::NormalizationForm_KC);
    if(reserved_names.contains(trimmed_name) == true) {
        // 是保留字
        return Result {
            .ok = false,
            .error = "name is reserved name"
        };
    };
    const int name_len = trimmed_name.length();
    if(name_len < MIN_NAME_LEN || name_len > MAX_NAME_LEN) {
        if(name_len > MAX_NAME_LEN) {
            // 名字太长
            return Result {
                .ok = false,
                .error = "name is too long"
            };
        }
        else {
            return Result {
                .ok = false,
                .error = "name is too short"
            };
        };
    };
    auto ret1 = check1(trimmed_name);
    if(ret1.ok == false) return ret1;
    auto ret2 = check2(trimmed_name);
    if(ret2.ok == false) return ret2;
    auto ret3 = check3(trimmed_name);
    if(ret3.ok == false) return ret3;
    return Result{
        .ok = true
    };

};



void UsernameValidator::delayValidate() {
    // 延迟验证机制，打开定时器 300ms
    delay_time->start();
};

void UsernameValidator::doValidate() {
    const QString input = user_name_edit->text();
    auto ret = validate(input);
    show_label->setText(ret.error);
};
