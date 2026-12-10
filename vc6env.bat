@echo off
set MSVCDir=C:\tools\vc6\VC98
set MSDevDir=C:\tools\vc6\Common\MSDev98
set PATH=%MSDevDir%\Bin;%MSVCDir%\Bin;%PATH%
set INCLUDE=%MSVCDir%\Include;%MSVCDir%\MFC\Include;%MSVCDir%\ATL\Include
set LIB=%MSVCDir%\Lib;%MSVCDir%\MFC\Lib
