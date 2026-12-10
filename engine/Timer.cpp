

#include <iostream>
//#include <functional>
#include <chrono>
#include "Timer.h"


Timer::Timer()
{
}

H_M_S Timer::GetTime()
{
    SecondsToTime();
    return timeplayed;
}

/*
void Timer::SecondsToTime()
Converts the class member seconds to hours minutes and seconds and saves it in the class member struct H_M_S timeplayed
*/
void Timer::SecondsToTime()
{
    unsigned hours, minutes = 0;
    unsigned remaining = seconds;
    hours = remaining / 3600;
    remaining = remaining - (hours * 3600);
    minutes = remaining / 60;
    remaining = remaining - ( minutes * 60);

    timeplayed.hours = hours;
    timeplayed.minutes = minutes;
    timeplayed.seconds = remaining;
}

/*
void Timer::StartTimer()
Starts the game timer. Calls Stop timer to make sure no timer is currently running.
*/
void Timer::StartTimer()
{
    StopTimer();
    seconds = 0;
    timerrunning = true;
    std::cout << "Timer Started\n";
    worker = std::thread(&Timer::RunTimer, this);
}
/*
void Timer::StopTimer()
Checks to see if a the timer thread worker is running. If so sets the flag timerunning to false and checks workers validiity for being stopped before returning
*/
void Timer::StopTimer()
{
    if(timerrunning){
        std::cout << "Timer Stopped\n";
    }
    timerrunning = false;
    //Wait for the thread to finish if it is active
    if (worker.joinable()){
        worker.join();
    }
}

/*
void Timer::RunTimer()
The entry point function for the worker thread
*/
void Timer::RunTimer()
{
    while(timerrunning == true){
        std::this_thread::sleep_for(std::chrono::seconds(1));
        //check if our callback is valid and call if so
        OnTick();
    }
}

/*
void Timer::OnTick()
A member Callback function that outputs the current seconds count
*/
void Timer::OnTick()
{
    ++seconds;
    //std::cout << "time: " << seconds << "\n";
}

Timer::~Timer()
{
    if (worker.joinable()){
        worker.join();
    }
}
