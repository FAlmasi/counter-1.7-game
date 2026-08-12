#ifndef ROTATINGLINKLIST_H
#define ROTATINGLINKLIST_H

#include <iostream>
#include <memory>
#include "Gun.h"

using namespace std;

class Node {
private:
    GunType IDguns;
    static int count;

public:
    weak_ptr<Node> pprev;
    shared_ptr<Node> pnext;

    Node(GunType id);
    ~Node();
    GunType getid();
    static int getcount();
    static void resetcount();
};

class IDguns {
private:
    shared_ptr<Node> phead;

public:
    IDguns();
    IDguns(const IDguns& other);            // Copy constructor
    IDguns(IDguns&& other) noexcept;        // Move constructor
    IDguns& operator=(const IDguns& other); // Copy assignment
    IDguns& operator=(IDguns&& other) noexcept; // Move assignment

    void addgun(GunType id);

    void deletegun(GunType dgun);

    GunType showgun(int index);
};

#endif // ROTATINGLINKLIST_H
