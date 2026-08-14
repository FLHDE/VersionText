#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define IMPORT __declspec(dllimport)

IMPORT UINT CreateID(LPCSTR str);

// Imported from Freelancer's Common.dll. Mirrors the INI_Reader class as
// declared in the FLSharp project (include/Common.h).
class INI_Reader
{
public:
    IMPORT INI_Reader();
    IMPORT ~INI_Reader();

    IMPORT bool open(LPCSTR path, bool throwExceptionOnFail = false);
    IMPORT bool read_header();
    IMPORT bool is_header(LPCSTR name);
    IMPORT LPCSTR get_header_ptr();
    IMPORT bool read_value();
    IMPORT bool is_value(LPCSTR name);
    IMPORT LPCSTR get_value_string(UINT index = 0);
    IMPORT bool get_value_bool(UINT index = 0);
    IMPORT float get_value_float(UINT index = 0);
    IMPORT int get_value_int(UINT index = 0);
    IMPORT LPCSTR get_name_ptr();
    IMPORT LPCSTR get_file_name() const;
    IMPORT void close();

private:
    BYTE data[0x1565];
};
