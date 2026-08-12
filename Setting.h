#ifndef COUNTER_1_7_2_SETTING_H
#define COUNTER_1_7_2_SETTING_H
#include "AllHeader.h"
class Setting
{
public:
    Setting();
    void set(unique_ptr<GameMap[]>& maps,unique_ptr<Gun[]>& guns,User &user);
};
#endif //COUNTER_1_7_2_SETTING_H
