#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define IMPORT __declspec(dllimport)

IMPORT UINT CreateID(LPCSTR str);

// Imported from Freelancer's Common.dll.
class IMPORT INI_Reader
{
public:
    INI_Reader();
    ~INI_Reader();

    bool open(LPCSTR path, bool throwExceptionOnFail = false);
    bool read_header();
    bool is_header(LPCSTR name);
    bool read_value();
    bool is_value(LPCSTR name);
    LPCSTR get_value_string(UINT index = 0);
    bool get_value_bool(UINT index = 0);
    float get_value_float(UINT index = 0);
    int get_value_int(UINT index = 0);
    UINT get_num_parameters() const;
    void close();

private:
    BYTE data[0x1565];
};
