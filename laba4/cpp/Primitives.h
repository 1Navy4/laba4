#pragma once
#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <semaphore>
#include <string>
#include <vector>

// Общий интерфейс блокировки (BasicLockable => работает с std::lock_guard, RAII)
class ILock {
public:
    virtual ~ILock() = default;
    virtual void lock() = 0;
    virtual void unlock() = 0;
    virtual std::string name() const = 0;
};

// Mutex: блокирующий примитив ОС, поток засыпает при ожидании
class MutexLock : public ILock {
public:
    void lock() override;
    void unlock() override;
    std::string name() const override { return "Mutex"; }
private:
    std::mutex m_;
};

// Semaphore: бинарный семафор (счётчик 0/1)
class SemaphoreLock : public ILock {
public:
    void lock() override;
    void unlock() override;
    std::string name() const override { return "Semaphore"; }
private:
    std::binary_semaphore s_{1};
};

// SpinLock: активное ожидание на атомарном флаге
class SpinLock : public ILock {
public:
    void lock() override;
    void unlock() override;
    std::string name() const override { return "SpinLock"; }
private:
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

// SpinWait: гибрид — немного крутимся, затем уступаем процессор, затем спим
class SpinWaitLock : public ILock {
public:
    void lock() override;
    void unlock() override;
    std::string name() const override { return "SpinWait"; }
private:
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

// Monitor: mutex + condition_variable (как lock/Monitor.Enter/Wait/Pulse)
class MonitorLock : public ILock {
public:
    void lock() override;
    void unlock() override;
    std::string name() const override { return "Monitor"; }
private:
    std::mutex m_;
    std::condition_variable cv_;
    bool busy_ = false;
};

// Все примитивы, кроме Barrier (он устроен иначе — см. Race.h)
std::vector<std::unique_ptr<ILock>> makeAllLocks();
