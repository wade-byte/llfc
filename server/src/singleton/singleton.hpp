#ifndef SINGLETON_H
#define SINGLETON_H

#include <memory>

// 提供了单例的模板，所有想要成为单例的类都可以直接继承该类，然后通过调用
// instance()方法获取自己唯一的实例

// 单例模板
template <class T>
class SingLeton {

public:
    SingLeton() = default;
    SingLeton(const SingLeton& ) = delete;
    SingLeton& operator=(const SingLeton& ) = delete;

    // 获取单例实例
    static T& instance() {
        static T instance_; // 线程安全的局部静态变量
        return instance_;
    }

};



#endif








