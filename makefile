# VC6 makefile

PLUGIN_NAME = VersionText
COMMON_LIB = Common.lib

CPP_FLAGS = /c /O2 /nologo /W3 /WX /GX /LD /MD
LD_FLAGS = /DLL /FILEALIGN:512 /NOLOGO
LIB_FLAGS = /NOLOGO /MACHINE:IX86

$(PLUGIN_NAME).dll: main.obj utils.obj color_cycle.obj sounds.obj Freelancer.obj main.res $(COMMON_LIB)
    link main.obj utils.obj color_cycle.obj sounds.obj Freelancer.obj $(COMMON_LIB) main.res $(LD_FLAGS) /OUT:$(PLUGIN_NAME).dll

.cpp.obj::
    cl $(CPP_FLAGS) $<

# Header dependencies. Objects are rebuilt when a header they include changes.
main.obj: utils.h version_text.h fl_func.h Freelancer.h color_cycle.h sounds.h
utils.obj: utils.h
color_cycle.obj: color_cycle.h Freelancer.h ini_reader.h
sounds.obj: sounds.h Freelancer.h ini_reader.h
Freelancer.obj: Freelancer.h fl_func.h

main.res: main.rc
    rc /fo main.res main.rc

$(COMMON_LIB): Common.def
    lib $(LIB_FLAGS) /def:Common.def /name:COMMON /out:$(COMMON_LIB)

clean:
    del *.dll *.obj *.RES *.lib *.exp
