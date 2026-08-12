#include "RotatingLinkList.h"

Node::Node(GunType id) : IDguns(id) {
    count++;
}
Node::~Node(){
    count--;
}
GunType Node::getid() { return IDguns; }

int Node::getcount(){return count;}
void Node::resetcount(){count=0;}

int Node::count =0;
IDguns::IDguns() : phead(nullptr) {}

IDguns::IDguns(const IDguns& other) {
    this->phead = other.phead;  // shared_ptr → کپی مشکلی نداره
}

IDguns::IDguns(IDguns&& other) noexcept {
    this->phead = std::move(other.phead);  // move ownership
}

IDguns& IDguns::operator=(const IDguns& other) {
    if (this != &other) {
        this->phead = other.phead;
    }
    return *this;
}

IDguns& IDguns::operator=(IDguns&& other) noexcept {
    if (this != &other) {
        this->phead = std::move(other.phead);
    }
    return *this;
}

void IDguns::addgun(GunType id)
{
    shared_ptr<Node> newnode = make_shared<Node>(id);

    if (!phead)
    {
        phead = newnode;
        newnode->pnext = newnode;
        newnode->pprev = newnode;
    }
    else
    {
        shared_ptr<Node> temp = phead;
        while (temp->pnext != phead)
        {
            temp = temp->pnext;
        }

        temp->pnext = newnode;
        newnode->pprev = temp;
        newnode->pnext = phead;
        phead->pprev = newnode;
    }
}

void IDguns::deletegun(GunType dgun)
{
    if (!phead)
    {
        cout << "error no member" << endl;
        return;
    }

    shared_ptr<Node> ptemp = phead;

    do
    {
        if (ptemp->getid() == dgun)
            break;
        ptemp = ptemp->pnext;
    } while (ptemp != phead);

    if (ptemp->getid() != dgun)
    {
        cout << "error no member" << endl;
        return;
    }

    if (ptemp->pnext == ptemp && ptemp->pprev.lock() == ptemp)
    {
        phead = nullptr;
        return;
    }

    if (ptemp == phead)
        phead = ptemp->pnext;

    shared_ptr<Node> prev = ptemp->pprev.lock();
    shared_ptr<Node> next = ptemp->pnext;

    prev->pnext = next;
    next->pprev = prev;
}
GunType IDguns::showgun(int index){
    if(index>Node::getcount()){
        //throw 
    }
    shared_ptr<Node> ptemp = phead;
    for(int i=1;i<index;i++){
        ptemp = ptemp->pnext;
    }
    return ptemp->getid();
}