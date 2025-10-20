#ifndef SINGLETON_H
#define SINGLETON_H

#include <memory>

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
    
private:
    std::shared_ptr<T> instance_;

};



#endif








