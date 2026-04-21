#include <iostream>
#include <chrono>
#include "Headers/Events.hpp"

using namespace std::chrono_literals;
#define Sleep(x) std::this_thread::sleep_for(x)

void TestConnect();
void TestWait();
void TestOnce();

int main() {
    // Connect Testing
    // TestConnect();
	
    // Wait Testing
    // TestWait();
	
    // Once Testing
    // TestOnce();
	
    return 0;
}

void TestConnect() {
	Event<int> ConnectEvent("Event");
	ConnectEvent.Connect([](int amount){
		std::cout << amount << ": " << "Fire in the hole\n";
	});
	for (int i = 1; i <= 10; i++) {
		ConnectEvent.Fire(i);
		Sleep(1s);
	}
}

void TestWait() {
	
	Event<> WaitEvent("Event");
	thread MyThread([&WaitEvent]{
		WaitEvent.Wait();
		std::cout << "Hello, World!\n";
	});
	
	Sleep(5s);
	WaitEvent.Fire();
	
	MyThread.join();
}

void TestOnce() {
	Event<> OnceEvent("Event");
	OnceEvent.Once([](){
		std::cout << "This fired once\n";
	});
	
	// Calls 10 times
	for (int i = 0; i < 10; i++) {
		Sleep(1s);
		OnceEvent.Fire();
	}
}