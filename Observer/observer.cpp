#include<bits/stdc++.h>
using namespace std;
class Observer;

class Subject{
    public:
    virtual void registerObserver(Observer* o) = 0;
    virtual void removeObserver(Observer* o) = 0;
    virtual void notifyObserver()= 0;
};

class Observer{
    public:
    virtual void update(float temp, float humi, float pres) = 0;
};

class Display_Interface{
    public:
    virtual void display() = 0;
};

class WeatherData: public Subject{
    protected: float temp, humi, pres;
    vector<Observer*> observer_list;
    public:
    void registerObserver(Observer* o) override{
        observer_list.push_back(o);
    }

    void removeObserver(Observer* o){
        observer_list.erase(remove(observer_list.begin(), observer_list.end(), o), observer_list.end());
    }


    void notifyObserver(){
        for(Observer* o:observer_list){
            o->update(temp, humi, pres);
        }
    }

    // these are already implemented
    void getTemperature(){

    }

    void getHumidity(){

    }

    void getPressure(){

    }

    void measurementsChanged(){
        notifyObserver();
    }

    void setMeasurements(float t, float h, float p){
        this->temp=t;
        this->humi=h;
        this->pres=p;
        measurementsChanged();
    }
};


class CurrentConditionDisplay:public Observer, public Display_Interface{
    protected: 
    float temp, humi, pres;
    public:
    CurrentConditionDisplay(WeatherData& w){
        w.registerObserver(this);
    }

    void update(float temp, float humi, float pres){
        this->temp = temp;
        this->humi=humi;
        this->pres=pres;

        display();
    }

    void display(){
        cout << "Current Conditions: " << temp << "F degrees and humidity " << humi << ".\n";
    }
};

int main() {
    WeatherData wd;

    CurrentConditionDisplay currentDisplay(wd);

    wd.setMeasurements(80.0, 65.0, 30.4);
    wd.setMeasurements(82.0, 70.0, 29.8);
    wd.setMeasurements(78.0, 90.0, 29.2);

    return 0;
}