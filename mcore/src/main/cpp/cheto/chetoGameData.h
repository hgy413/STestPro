#ifndef CHETO_GAMEDATA_H
#define CHETO_GAMEDATA_H

#include <string>

class chetoGameData {
public:
    chetoGameData();
    ~chetoGameData();

public:
    std::string soname = "";
    u_long sobase = 0;
};


#endif //CHETO_GAMEDATA_H
