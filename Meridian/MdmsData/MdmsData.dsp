# Microsoft Developer Studio Project File - Name="MdmsData" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Dynamic-Link Library" 0x0102

CFG=MdmsData - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MdmsData.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MdmsData.mak" CFG="MdmsData - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MdmsData - Win32 Release" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE "MdmsData - Win32 Debug" (based on "Win32 (x86) Dynamic-Link Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MdmsData - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "..\bin\Release"
# PROP Intermediate_Dir "..\obj\MdmsData\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I "." /I ".." /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /D "NDEBUG" /D "_AFXEXT" /D "_WINDLL" /D "MDMS_BUILD_MDMSDATA" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /dll /machine:I386 /out:"..\bin\Release\MdmsData.dll" /implib:"..\bin\Release\MdmsData.lib" odbc32.lib odbccp32.lib ..\bin\Release\MdmsCommon.lib

!ELSEIF  "$(CFG)" == "MdmsData - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\bin\Debug"
# PROP Intermediate_Dir "..\obj\MdmsData\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MDd /W3 /GX /Gm /ZI /Od /I "." /I ".." /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /D "_DEBUG" /D "_AFXEXT" /D "_WINDLL" /D "MDMS_BUILD_MDMSDATA" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /dll /debug /pdbtype:sept /machine:I386 /out:"..\bin\Debug\MdmsData.dll" /implib:"..\bin\Debug\MdmsData.lib" odbc32.lib odbccp32.lib ..\bin\Debug\MdmsCommon.lib

!ENDIF 

# Begin Target

# Name "MdmsData - Win32 Release"
# Name "MdmsData - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\Connection\DbConnection.cpp
# End Source File
# Begin Source File

SOURCE=.\Dao\CustomerDao.cpp
# End Source File
# Begin Source File

SOURCE=.\Dao\DaoBase.cpp
# End Source File
# Begin Source File

SOURCE=.\Dao\ProductDao.cpp
# End Source File
# Begin Source File

SOURCE=.\Dao\ReferenceDao.cpp
# End Source File
# Begin Source File

SOURCE=.\Dao\UserDao.cpp
# End Source File
# Begin Source File

SOURCE=.\Dialect\SqlDialect.cpp
# End Source File
# Begin Source File

SOURCE=.\MdmsData.cpp
# End Source File
# Begin Source File

SOURCE=.\Recordsets\DbResult.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\Connection\DbConnection.h
# End Source File
# Begin Source File

SOURCE=.\Dao\CustomerDao.h
# End Source File
# Begin Source File

SOURCE=.\Dao\DaoBase.h
# End Source File
# Begin Source File

SOURCE=.\Dao\ProductDao.h
# End Source File
# Begin Source File

SOURCE=.\Dao\ReferenceDao.h
# End Source File
# Begin Source File

SOURCE=.\Dao\UserDao.h
# End Source File
# Begin Source File

SOURCE=.\Dialect\SqlDialect.h
# End Source File
# Begin Source File

SOURCE=.\Recordsets\DbResult.h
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
