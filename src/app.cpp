#include <iostream>
#include <chrono>
#include <thread>
#include "heartbit.h"

int main()
{
    using namespace std::chrono_literals;

    for (int i = 0; i < 10; ++i)
    {
        heartbit(i);
        std::this_thread::sleep_for(1s);
    }

    return 0;
}