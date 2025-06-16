//
// Created by 80718 on 2023/2/6.
//

#ifndef VIRTUALAPP_PATCHUTILS_H
#define VIRTUALAPP_PATCHUTILS_H

#include <string>
#include <jni.h>
#include <vector>

class byteFixInfo {
public:
    ~byteFixInfo() {
        if (bits != nullptr) {
            delete[] bits;
        }
    }

public:
    unsigned long offset;
    unsigned char *bits;
    int bitsize;
};
typedef byteFixInfo* byteFixInfoPtr;

namespace patchUtils {
    void parseData(jstring patchData);
    void patchData(jstring soPath);
    void patchData(std::string strPath);

    //
    std::vector<std::string> parseSplit(std::string s, std::string delimiter);
    int parseHexStrToByte(const char s[], unsigned char bits[]);
    void parseStrReplace(std::string &strBase, std::string strSrc, std::string strDes);
    std::string parseByteToHexStr(unsigned char *bits, int bitsize);
};


#endif //VIRTUALAPP_PATCHUTILS_H
