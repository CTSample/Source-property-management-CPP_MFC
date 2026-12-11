# Microsoft Developer Studio Project File - Name="MdmsCommon" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=MdmsCommon - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MdmsCommon.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MdmsCommon.mak" CFG="MdmsCommon - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MdmsCommon - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "MdmsCommon - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MdmsCommon - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "..\bin\Release"
# PROP Intermediate_Dir "..\obj\MdmsCommon\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I "." /I ".." /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /D "NDEBUG" /D "_AFXEXT" /D "_WINDLL" /D "MDMS_BUILD_MDMSCOMMON" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /dll /machine:I386 /out:"..\bin\Release\MdmsCommon.dll" /implib:"..\bin\Release\MdmsCommon.lib" advapi32.lib oleaut32.lib

!ELSEIF  "$(CFG)" == "MdmsCommon - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\bin\Debug"
# PROP Intermediate_Dir "..\obj\MdmsCommon\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MDd /W3 /GX /Gm /ZI /Od /I "." /I ".." /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /D "_DEBUG" /D "_AFXEXT" /D "_WINDLL" /D "MDMS_BUILD_MDMSCOMMON" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /dll /debug /pdbtype:sept /machine:I386 /out:"..\bin\Debug\MdmsCommon.dll" /implib:"..\bin\Debug\MdmsCommon.lib" advapi32.lib oleaut32.lib

!ENDIF 

# Begin Target

# Name "MdmsCommon - Win32 Release"
# Name "MdmsCommon - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\Domain\Entities.cpp
# End Source File
# Begin Source File

SOURCE=.\Exceptions\MdmsException.cpp
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\Crypto.cpp
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\CsvFile.cpp
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\EventHub.cpp
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\Logger.cpp
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\MdmsConfig.cpp
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\MdmsUtil.cpp
# End Source File
# Begin Source File

SOURCE=.\MdmsCommon.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\Compat2001.h
# End Source File
# Begin Source File

SOURCE=.\Domain\Entities.h
# End Source File
# Begin Source File

SOURCE=.\Exceptions\MdmsException.h
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\Crypto.h
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\CsvFile.h
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\EventHub.h
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\Logger.h
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\MdmsConfig.h
# End Source File
# Begin Source File

SOURCE=.\Infrastructure\MdmsUtil.h
# End Source File
# Begin Source File

SOURCE=.\MdmsConstants.h
# End Source File
# Begin Source File

SOURCE=.\MdmsErrors.h
# End Source File
# Begin Source File

SOURCE=.\MdmsMessages.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# End Group
# End Target
# End Project
