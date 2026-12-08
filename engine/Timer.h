#ifndef TIMER_H

#include <iostream>
#include <atomic>
#include <thread>

#include <functional>
#include <chrono>

#define TIMER_H

struct H_M_S
{
    unsigned hours;
    unsigned minutes;
    unsigned seconds;
};

class Timer
{
    public:
        Timer();
        ~Timer();

    private:
        H_M_S timeplayed = {};
        std::atomic<bool> timerrunning = false;
        std::atomic<unsigned> seconds{0};
        std::thread worker = {};

    public:
        H_M_S GetTime();
        void StartTimer();
        void StopTimer();

    private:
        void OnTick();
        void RunTimer();
        void SecondsToTime();

    public:
        //following prevent copying of this class either through Timer b(a); or Timer b; b = a;
        //why the fuck anyone would want to copy a timer is beyond me
        Timer(const Timer&) = delete;
        Timer& operator=(const Timer&) = delete;
};


#endif // TIMER_H
