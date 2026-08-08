# VC6 makefile

PLUGIN_NAME = VersionText

CPP_FLAGS = /c /O2 /nologo /W3 /WX /LD /MD
LD_FLAGS = /DLL /FILEALIGN:512 /NOLOGO

$(PLUGIN_NAME).dll: main.obj utils.obj main.res
    link main.obj utils.obj main.res $(LD_FLAGS) /OUT:$(PLUGIN_NAME).dll

.cpp.obj::
    cl $(CPP_FLAGS) $<

main.res: main.rc
    rc /fo main.res main.rc

clean:
    del *.dll *.obj *.RES *.lib
