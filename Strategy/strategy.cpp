#include<iostream>
using namespace std;

class FlyBehaviour{
    public:
    virtual void fly()=0;
};

class QuackBehaviour{
    public:
    virtual void quack()=0;
};

class NoFly: public FlyBehaviour{
    void fly() override{
        cout<<"Can't fly!\n";
    }
};

class FlyWithWings: public FlyBehaviour{
    void fly() override {
        cout<<"Flying with wings!\n";
    }

};

class Quack: public QuackBehaviour{
    void quack() override{
        cout<<"Quack Quack..\n";
    }
};

class Squeak: public QuackBehaviour{
    void quack() override{
        cout<<"Squeak Squeak..\n";
    }
};

class Silence: public QuackBehaviour{
    void quack() override{
        cout<<"Silence..\n";
    }
};

class Duck{
    public:
    FlyBehaviour* flybehaviour;
    QuackBehaviour* quackbehaviour;

    virtual void display()=0;
    void flying(){
        flybehaviour->fly();
    }

    void quacking(){
        quackbehaviour->quack();
    }
};

class MallardDuck: public Duck{
    public:
    MallardDuck(){
        flybehaviour= new FlyWithWings();
        quackbehaviour = new Squeak();
    }
    
    void display() override{
        cout<<"I am a Mallard Duck.\n";
    }
};

int main(){
    MallardDuck md;
    md.display();
    md.flying();
    md.quacking();

    return 0;
}