#ifndef ERRORSHOWDECORATOR_H
#define ERRORSHOWDECORATOR_H


#include <QObject>

class QLineEdit;
class Validator;

// 负责登录端、注册端等的错误实时检测
class ErrorShowDecorator : public QObject {
    Q_OBJECT
public:
    ErrorShowDecorator(QLineEdit* lineedit, Validator* m_validator, QObject* parent = nullptr);


private:

    QLineEdit* m_lineedit;
    Validator* m_validator;
};







#endif

