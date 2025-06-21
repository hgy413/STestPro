#ifndef CHETO_GAMEDATA_H
#define CHETO_GAMEDATA_H

#include <string>

class chetoGameData {
public:
    chetoGameData();
    ~chetoGameData();

    void initRemoteData(u_long so_base, std::string so_name);

public:
    std::string soname = "";
    u_long sobase = 0;

    u_long gameManager_add_off = 0;
    u_long getGlobalClass_fun_off = 0;
    u_long getClassFunc_fun_off = 0;


    u_long table_off = 0;

public:
    bool mIsInit = false;

};


#endif //CHETO_GAMEDATA_H
