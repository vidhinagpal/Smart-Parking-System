#include<iostream>
#include<list>
#include<queue>
#include<map>
#include<ctime>
using namespace std;

class Vehicle{
protected:
    string number;
    string type;

public:
    Vehicle(string n,string t){
        number=n;
        type=t;
    }

    string getNumber(){
        return number;
    }

    string getType(){
        return type;
    }
};

class SmallCar:public Vehicle{
public:
    SmallCar(string n):Vehicle(n,"SMALL"){}
};

class MediumCar:public Vehicle{
public:
    MediumCar(string n):Vehicle(n,"MEDIUM"){}
};

class LargeTruck:public Vehicle{
public:
    LargeTruck(string n):Vehicle(n,"LARGE"){}
};

class ParkingSlot{
    int id;
    string size;
    bool occupied;

public:
    ParkingSlot(int i,string s){
        id=i;
        size=s;
        occupied=false;
    }

    bool isFree(){
        return !occupied;
    }

    void park(){
        occupied=true;
    }

    void leave(){
        occupied=false;
    }

    string getSize(){
        return size;
    }

    int getId(){
        return id;
    }
};

class Ticket{
    string id;
    time_t inTime,outTime;

public:
    Ticket(string t){
        id=t;
        inTime=time(0);
    }

    void exit(){
        outTime=time(0);
    }

    double bill(){
        double mins=difftime(outTime,inTime)/60;
        return mins*2;
    }
};

class ParkingSystem{
    list<Vehicle*>vehicles;        // Linked list
    queue<Vehicle*>waitQ;          // Queue for waiting vehicles
    list<ParkingSlot>slots;
    map<string,Ticket*>tickets;
    map<string,int>ticketSlot;

public:

    ParkingSystem(){
        for(int i=1;i<=10;i++){
            if(i<=4) slots.push_back(ParkingSlot(i,"SMALL"));
            else if(i<=7) slots.push_back(ParkingSlot(i,"MEDIUM"));
            else slots.push_back(ParkingSlot(i,"LARGE"));
        }
    }

    void tryParkingFromQueue(){
        if(waitQ.empty()) return;

        Vehicle* v=waitQ.front();

        for(auto &s:slots){
            if(s.isFree() && s.getSize()==v->getType()){
                s.park();
                vehicles.push_back(v);

                string tid="T"+v->getNumber();
                tickets[tid]=new Ticket(tid);
                ticketSlot[tid]=s.getId();

                cout<<"Vehicle from queue parked, Ticket: "<<tid<<endl;

                waitQ.pop();
                return;
            }
        }
    }

    void parkVehicle(Vehicle* v){

        for(auto &s:slots){
            if(s.isFree() && s.getSize()==v->getType()){
                s.park();
                vehicles.push_back(v);

                string tid="T"+v->getNumber();
                tickets[tid]=new Ticket(tid);
                ticketSlot[tid]=s.getId();

                cout<<"Parked, Ticket: "<<tid<<endl;
                return;
            }
        }

        waitQ.push(v);
        cout<<"No slot, added to waiting queue\n";
    }

    void removeVehicle(string tid){

        if(tickets.find(tid)==tickets.end()){
            cout<<"Invalid ticket\n";
            return;
        }

        Ticket* t=tickets[tid];
        t->exit();

        cout<<"Bill = "<<t->bill()<<endl;

        int slotId=ticketSlot[tid];

        for(auto &s:slots){
            if(s.getId()==slotId){
                s.leave();
                break;
            }
        }

        vehicles.pop_front();
        tickets.erase(tid);
        ticketSlot.erase(tid);

        // try to park waiting vehicle
        tryParkingFromQueue();
    }

    void showSlots(){

        for(auto &s:slots){
            if(s.isFree())
                cout<<"Slot "<<s.getId()<<" free\n";
            else
                cout<<"Slot "<<s.getId()<<" occupied\n";
        }

        cout<<"Waiting vehicles: "<<waitQ.size()<<endl;
    }
};

int main(){

    ParkingSystem ps;
    int choice;

    while(true){
        cout<<"\n1.Park Vehicle\n2.Remove Vehicle\n3.Show Slots\n4.Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        if(choice==1){
            string num,type;

            cout<<"Enter vehicle number: ";
            cin>>num;
            cout<<"Enter type (SMALL/MEDIUM/LARGE): ";
            cin>>type;

            Vehicle* v;

            if(type=="SMALL") v=new SmallCar(num);
            else if(type=="MEDIUM") v=new MediumCar(num);
            else v=new LargeTruck(num);

            ps.parkVehicle(v);
        }

        else if(choice==2){
            string tid;
            cout<<"Enter ticket id: ";
            cin>>tid;

            ps.removeVehicle(tid);
        }

        else if(choice==3){
            ps.showSlots();
        }

        else if(choice==4){
            break;
        }

        else{
            cout<<"Invalid choice\n";
        }
    }

    return 0;
}
