#pragma once

#define NAKED __declspec(naked)

#define FL_FUNC(func, addr) \
    NAKED func \
    { \
        __asm mov eax, addr \
        __asm jmp eax \
    }
