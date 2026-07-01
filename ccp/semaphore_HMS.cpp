#include <iostream>
#include <thread>
#include <mutex>
#include <semaphore>
#include <chrono>

using namespace std;

mutex mtx;

counting_semaphore<4> icuBeds(4);
counting_semaphore<3> ventilators(3);
counting_semaphore<2> operationTheaters(2);
counting_semaphore<1> mriMachines(1);

void emergency()
{
    cout << "Emergency waiting for ICU Bed" << endl;
    icuBeds.acquire();

    cout << "Emergency using ICU Bed" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    icuBeds.release();
    cout << "Emergency released ICU Bed" << endl;

    cout << "Emergency waiting for Ventilator" << endl;
    ventilators.acquire();

    cout << "Emergency using Ventilator" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    ventilators.release();
    cout << "Emergency released Ventilator" << endl;

    cout << "Emergency completed" << endl;
}

void icu()
{
    cout << "ICU waiting for ICU Bed" << endl;
    icuBeds.acquire();

    cout << "ICU using ICU Bed" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    icuBeds.release();
    cout << "ICU released ICU Bed" << endl;

    cout << "ICU waiting for MRI Machine" << endl;
    mriMachines.acquire();

    cout << "ICU using MRI Machine" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    mriMachines.release();
    cout << "ICU released MRI Machine" << endl;

    cout << "ICU completed" << endl;
}

void surgery()
{
    cout << "Surgery waiting for Operation Theater" << endl;
    operationTheaters.acquire();

    cout << "Surgery using Operation Theater" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    operationTheaters.release();
    cout << "Surgery released Operation Theater" << endl;

    cout << "Surgery completed" << endl;
}

void radiology()
{
    cout << "Radiology waiting for MRI Machine" << endl;
    mriMachines.acquire();

    cout << "Radiology using MRI Machine" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    mriMachines.release();
    cout << "Radiology released MRI Machine" << endl;

    cout << "Radiology completed" << endl;
}

void cardiology()
{
    cout << "Cardiology waiting for Ventilator" << endl;
    ventilators.acquire();

    cout << "Cardiology using Ventilator" << endl;
    this_thread::sleep_for(chrono::seconds(1));

    ventilators.release();
    cout << "Cardiology released Ventilator" << endl;

    cout << "Cardiology completed" << endl;
}

int main()
{
    thread t1(emergency);
    thread t2(icu);
    thread t3(surgery);
    thread t4(radiology);
    thread t5(cardiology);

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();

    cout << "All departments completed their work." << endl;

    return 0;
}