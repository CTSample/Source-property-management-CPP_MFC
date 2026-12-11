# Microsoft Developer Studio Project File - Name="MdmsClient" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=MdmsClient - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "MdmsClient.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "MdmsClient.mak" CFG="MdmsClient - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "MdmsClient - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "MdmsClient - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "MdmsClient - Win32 Release"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "..\bin\Release"
# PROP Intermediate_Dir "..\obj\MdmsClient\Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O2 /I "." /I ".." /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /D "NDEBUG" /D "MDMS_BUILD_MDMSCLIENT" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /machine:I386 /out:"..\bin\Release\MeridianDMS.exe" version.lib winmm.lib shlwapi.lib comctl32.lib ..\bin\Release\MdmsBusiness.lib ..\bin\Release\MdmsData.lib ..\bin\Release\MdmsCommon.lib

!ELSEIF  "$(CFG)" == "MdmsClient - Win32 Debug"

# PROP BASE Use_MFC 6
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 6
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "..\bin\Debug"
# PROP Intermediate_Dir "..\obj\MdmsClient\Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GX /O2 /D "WIN32" /D "_MBCS" /YX /FD /c
# ADD CPP /nologo /MDd /W3 /GX /Gm /ZI /Od /I "." /I ".." /D "WIN32" /D "_WINDOWS" /D "_MBCS" /D "_AFXDLL" /D "_DEBUG" /D "MDMS_BUILD_MDMSCLIENT" /Yu"stdafx.h" /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG" /d "_AFXDLL"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 /nologo /subsystem:windows /machine:I386
# ADD LINK32 /nologo /subsystem:windows /debug /pdbtype:sept /machine:I386 /out:"..\bin\Debug\MeridianDMS.exe" version.lib winmm.lib shlwapi.lib comctl32.lib ..\bin\Debug\MdmsBusiness.lib ..\bin\Debug\MdmsData.lib ..\bin\Debug\MdmsCommon.lib

!ENDIF 

# Begin Target

# Name "MdmsClient - Win32 Release"
# Name "MdmsClient - Win32 Debug"
# Begin Group "Source Files"

# PROP Default_Filter "cpp;c;cxx;rc;def;r;odl;idl;hpj;bat"
# Begin Source File

SOURCE=.\ChildFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\Documents\MdmsDoc.cpp
# End Source File
# Begin Source File

SOURCE=.\MainFrm.cpp
# End Source File
# Begin Source File

SOURCE=.\MdmsClient.cpp
# End Source File
# Begin Source File

SOURCE=.\StdAfx.cpp
# ADD CPP /Yc"stdafx.h"
# End Source File
# Begin Source File

SOURCE=.\UI\Common\DetailDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\Common\FindDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\Common\GridView.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\Home\DashboardView.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\Login\ChangePwdDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\UI\Login\LoginDlg.cpp
# End Source File
# Begin Source File

SOURCE=.\MdmsClient.rc
# End Source File
# End Group
# Begin Group "Header Files"

# PROP Default_Filter "h;hpp;hxx;hm;inl"
# Begin Source File

SOURCE=.\ChildFrm.h
# End Source File
# Begin Source File

SOURCE=.\Documents\MdmsDoc.h
# End Source File
# Begin Source File

SOURCE=.\MainFrm.h
# End Source File
# Begin Source File

SOURCE=.\MdmsClient.h
# End Source File
# Begin Source File

SOURCE=.\resource.h
# End Source File
# Begin Source File

SOURCE=.\StdAfx.h
# End Source File
# Begin Source File

SOURCE=.\UI\Common\DetailDlg.h
# End Source File
# Begin Source File

SOURCE=.\UI\Common\FindDlg.h
# End Source File
# Begin Source File

SOURCE=.\UI\Common\GridView.h
# End Source File
# Begin Source File

SOURCE=.\UI\Home\DashboardView.h
# End Source File
# Begin Source File

SOURCE=.\UI\Login\ChangePwdDlg.h
# End Source File
# Begin Source File

SOURCE=.\UI\Login\LoginDlg.h
# End Source File
# End Group
# Begin Group "Resource Files"

# PROP Default_Filter "ico;cur;bmp;dlg;rc2;rct;bin;rgs;gif;jpg;jpeg;jpe"
# Begin Source File

SOURCE=.\res\MdmsClient.ico
# End Source File
# End Group
# End Target
# End Project
