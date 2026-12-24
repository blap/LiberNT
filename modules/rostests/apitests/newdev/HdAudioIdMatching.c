/*
 * PROJECT:     LiberNT API tests
 * LICENSE:     GPL-2.0-or-later (https://spdx.org/licenses/GPL-2.0-or-later)
 * PURPOSE:     Test which PCI IDs of hdaudbus.inf UpdateDriverForPlugAndPlayDevices matches
 * COPYRIGHT:   Copyright 2026 Bruno Pio <913963+blap@users.noreply.github.com>
 */

#include <apitest.h>
#include <windows.h>
#include <setupapi.h>
#include <newdev.h>
#include <stdio.h>

#define HD_HWID    L"PCI\\VEN_8086&DEV_7A50&CC_0401"
#define NEIGH_HWID L"PCI\\VEN_8086&DEV_7A51&CC_0401"

static const GUID SystemClass = { 0x4d36e97d, 0xe325, 0x11ce, { 0xbf, 0xc1, 0x08, 0x00, 0x2b, 0xe1, 0x03, 0x18 } };

static const char OriginalInf[] =
    "; PROJECT:     LiberNT HD Audio bus driver\r\n"
    "; LICENSE:     GPL-2.0-or-later (https://spdx.org/licenses/GPL-2.0-or-later)\r\n"
    "; PURPOSE:     Installs the bus driver of HD Audio controllers\r\n"
    "; COPYRIGHT:   Copyright 2026 LiberNT\r\n"
    "\r\n"
    "[Version]\r\n"
    "Signature = \"$Windows NT$\"\r\n"
    "Class = System\r\n"
    "ClassGuid = {4d36e97d-e325-11ce-bfc1-08002be10318}\r\n"
    "Provider = %LiberNT%\r\n"
    "DriverVer = 12/17/2026,10.0.26100.1\r\n"
    "PnPLockdown = 1\r\n"
    "\r\n"
    "[SourceDisksNames]\r\n"
    "1 = %Disk%\r\n"
    "\r\n"
    "[SourceDisksFiles]\r\n"
    "hdaudbus.sys = 1\r\n"
    "\r\n"
    "[DestinationDirs]\r\n"
    "HdAudBus.CopyList = 12\r\n"
    "\r\n"
    "[Manufacturer]\r\n"
    "%LiberNT% = HdAudBus,NTamd64,NTx86,NTarm64\r\n"
    "\r\n"
    "[ControlFlags]\r\n"
    "ExcludeFromSelect = *\r\n"
    "\r\n"
    "[HdAudBus.NTamd64]\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\CC_0403\r\n"
    "; Controllers of Intel that report the class of a multimedia device because of their signal processor\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D70&CC_0401 ; Intel Skylake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D71&CC_0401 ; Intel Kaby Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_5A98&CC_0401 ; Intel Apollo Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_3198&CC_0401 ; Intel Gemini Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_02C8&CC_0401 ; Intel Comet Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_34C8&CC_0401 ; Intel Ice Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_4DC8&CC_0401 ; Intel Jasper Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A0C8&CC_0401 ; Intel Tiger Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51C8&CC_0401 ; Intel Alder Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CC&CC_0401 ; Intel Alder Lake-M\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_54C8&CC_0401 ; Intel Alder Lake-N\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CA&CC_0401 ; Intel Raptor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7E28&CC_0401 ; Intel Meteor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7728&CC_0401 ; Intel Arrow Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A828&CC_0401 ; Intel Lunar Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_D328&CC_0401 ; Intel Nova Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E328&CC_0401 ; Intel Panther Lake-H\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E428&CC_0401 ; Intel Panther Lake\r\n"
    "\r\n"
    "[HdAudBus.NTx86]\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\CC_0403\r\n"
    "; Controllers of Intel that report the class of a multimedia device because of their signal processor\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D70&CC_0401 ; Intel Skylake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D71&CC_0401 ; Intel Kaby Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_5A98&CC_0401 ; Intel Apollo Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_3198&CC_0401 ; Intel Gemini Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_02C8&CC_0401 ; Intel Comet Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_34C8&CC_0401 ; Intel Ice Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_4DC8&CC_0401 ; Intel Jasper Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A0C8&CC_0401 ; Intel Tiger Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51C8&CC_0401 ; Intel Alder Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CC&CC_0401 ; Intel Alder Lake-M\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_54C8&CC_0401 ; Intel Alder Lake-N\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CA&CC_0401 ; Intel Raptor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7E28&CC_0401 ; Intel Meteor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7728&CC_0401 ; Intel Arrow Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A828&CC_0401 ; Intel Lunar Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_D328&CC_0401 ; Intel Nova Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E328&CC_0401 ; Intel Panther Lake-H\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E428&CC_0401 ; Intel Panther Lake\r\n"
    "\r\n"
    "[HdAudBus.NTarm64]\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\CC_0403\r\n"
    "\r\n"
    "[HdAudBus_Device]\r\n"
    "CopyFiles = HdAudBus.CopyList\r\n"
    "AddReg = HdAudBus.AddReg\r\n"
    "\r\n"
    "[HdAudBus.CopyList]\r\n"
    "hdaudbus.sys\r\n"
    "\r\n"
    "[HdAudBus.AddReg]\r\n"
    "HKR,Settings,DeviceDescription_FUNC_01,,\"Audio Device on High Definition Audio Bus\"\r\n"
    "HKR,Settings,DeviceDescription_FUNC_02,,\"Modem Device on High Definition Audio Bus\"\r\n"
    "HKR,Settings,DeviceDescription_Default,,\"Unknown Device on High Definition Audio Bus\"\r\n"
    "HKR,Settings,DeviceLocation,,\"Internal High Definition Audio Bus\"\r\n"
    "\r\n"
    "[HdAudBus_Device.HW]\r\n"
    "AddReg = HdAudBus.HW.AddReg\r\n"
    "\r\n"
    "[HdAudBus.HW.AddReg]\r\n"
    "HKR,Interrupt Management,,0x00000010\r\n"
    "HKR,Interrupt Management\\MessageSignaledInterruptProperties,,0x00000010\r\n"
    "HKR,Interrupt Management\\MessageSignaledInterruptProperties,MSISupported,0x00010001,0\r\n"
    "\r\n"
    "[HdAudBus_Device.Services]\r\n"
    "AddService = HDAudBus, 0x00000002, HdAudBus.Service\r\n"
    "\r\n"
    "[HdAudBus.Service]\r\n"
    "DisplayName = %HdAudBus.ServiceDesc%\r\n"
    "ServiceType = 1\r\n"
    "StartType = 3\r\n"
    "ErrorControl = 1\r\n"
    "ServiceBinary = %12%\\hdaudbus.sys\r\n"
    "LoadOrderGroup = Extended Base\r\n"
    "\r\n"
    "[Strings]\r\n"
    "LiberNT = \"LiberNT\"\r\n"
    "Disk = \"LiberNT Installation Media\"\r\n"
    "HdAudio.DeviceDesc = \"High Definition Audio Controller\"\r\n"
    "HdAudBus.ServiceDesc = \"High Definition Audio Bus Driver\"\r\n";

static const char UpdatedInf[] =
    "; PROJECT:     LiberNT HD Audio bus driver\r\n"
    "; LICENSE:     GPL-2.0-or-later (https://spdx.org/licenses/GPL-2.0-or-later)\r\n"
    "; PURPOSE:     Installs the bus driver of HD Audio controllers\r\n"
    "; COPYRIGHT:   Copyright 2026 LiberNT\r\n"
    "\r\n"
    "[Version]\r\n"
    "CatalogFile = lnthdupd.cat\r\n"
    "Signature = \"$Windows NT$\"\r\n"
    "Class = System\r\n"
    "ClassGuid = {4d36e97d-e325-11ce-bfc1-08002be10318}\r\n"
    "Provider = %LiberNT%\r\n"
    "DriverVer = 12/17/2026,10.0.26100.1\r\n"
    "PnPLockdown = 1\r\n"
    "\r\n"
    "[SourceDisksNames]\r\n"
    "1 = %Disk%\r\n"
    "\r\n"
    "[SourceDisksFiles]\r\n"
    "hdaudbus.sys = 1\r\n"
    "\r\n"
    "[DestinationDirs]\r\n"
    "HdAudBus.CopyList = 12\r\n"
    "\r\n"
    "[Manufacturer]\r\n"
    "%LiberNT% = HdAudBus,NTamd64,NTx86,NTarm64\r\n"
    "\r\n"
    "[ControlFlags]\r\n"
    "ExcludeFromSelect = *\r\n"
    "\r\n"
    "[HdAudBus.NTamd64]\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\CC_0403\r\n"
    "; Controllers of Intel that report the class of a multimedia device because of their signal processor\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D70&CC_0401 ; Intel Skylake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D71&CC_0401 ; Intel Kaby Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_5A98&CC_0401 ; Intel Apollo Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_3198&CC_0401 ; Intel Gemini Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_02C8&CC_0401 ; Intel Comet Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_34C8&CC_0401 ; Intel Ice Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_4DC8&CC_0401 ; Intel Jasper Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A0C8&CC_0401 ; Intel Tiger Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51C8&CC_0401 ; Intel Alder Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CC&CC_0401 ; Intel Alder Lake-M\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_54C8&CC_0401 ; Intel Alder Lake-N\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CA&CC_0401 ; Intel Raptor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7A50&CC_0401 ; Intel 700 Series Chipset\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7E28&CC_0401 ; Intel Meteor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7728&CC_0401 ; Intel Arrow Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A828&CC_0401 ; Intel Lunar Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_D328&CC_0401 ; Intel Nova Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E328&CC_0401 ; Intel Panther Lake-H\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E428&CC_0401 ; Intel Panther Lake\r\n"
    "\r\n"
    "[HdAudBus.NTx86]\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\CC_0403\r\n"
    "; Controllers of Intel that report the class of a multimedia device because of their signal processor\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D70&CC_0401 ; Intel Skylake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_9D71&CC_0401 ; Intel Kaby Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_5A98&CC_0401 ; Intel Apollo Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_3198&CC_0401 ; Intel Gemini Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_02C8&CC_0401 ; Intel Comet Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_34C8&CC_0401 ; Intel Ice Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_4DC8&CC_0401 ; Intel Jasper Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A0C8&CC_0401 ; Intel Tiger Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51C8&CC_0401 ; Intel Alder Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CC&CC_0401 ; Intel Alder Lake-M\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_54C8&CC_0401 ; Intel Alder Lake-N\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_51CA&CC_0401 ; Intel Raptor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7A50&CC_0401 ; Intel 700 Series Chipset\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7E28&CC_0401 ; Intel Meteor Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_7728&CC_0401 ; Intel Arrow Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_A828&CC_0401 ; Intel Lunar Lake-P\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_D328&CC_0401 ; Intel Nova Lake\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E328&CC_0401 ; Intel Panther Lake-H\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\VEN_8086&DEV_E428&CC_0401 ; Intel Panther Lake\r\n"
    "\r\n"
    "[HdAudBus.NTarm64]\r\n"
    "%HdAudio.DeviceDesc% = HdAudBus_Device, PCI\\CC_0403\r\n"
    "\r\n"
    "[HdAudBus_Device]\r\n"
    "CopyFiles = HdAudBus.CopyList\r\n"
    "AddReg = HdAudBus.AddReg\r\n"
    "\r\n"
    "[HdAudBus.CopyList]\r\n"
    "hdaudbus.sys\r\n"
    "\r\n"
    "[HdAudBus.AddReg]\r\n"
    "HKR,Settings,DeviceDescription_FUNC_01,,\"Audio Device on High Definition Audio Bus\"\r\n"
    "HKR,Settings,DeviceDescription_FUNC_02,,\"Modem Device on High Definition Audio Bus\"\r\n"
    "HKR,Settings,DeviceDescription_Default,,\"Unknown Device on High Definition Audio Bus\"\r\n"
    "HKR,Settings,DeviceLocation,,\"Internal High Definition Audio Bus\"\r\n"
    "\r\n"
    "[HdAudBus_Device.HW]\r\n"
    "AddReg = HdAudBus.HW.AddReg\r\n"
    "\r\n"
    "[HdAudBus.HW.AddReg]\r\n"
    "HKR,Interrupt Management,,0x00000010\r\n"
    "HKR,Interrupt Management\\MessageSignaledInterruptProperties,,0x00000010\r\n"
    "HKR,Interrupt Management\\MessageSignaledInterruptProperties,MSISupported,0x00010001,0\r\n"
    "\r\n"
    "[HdAudBus_Device.Services]\r\n"
    "AddService = HDAudBus, 0x00000002, HdAudBus.Service\r\n"
    "\r\n"
    "[HdAudBus.Service]\r\n"
    "DisplayName = %HdAudBus.ServiceDesc%\r\n"
    "ServiceType = 1\r\n"
    "StartType = 3\r\n"
    "ErrorControl = 1\r\n"
    "ServiceBinary = %12%\\hdaudbus.sys\r\n"
    "LoadOrderGroup = Extended Base\r\n"
    "\r\n"
    "[Strings]\r\n"
    "LiberNT = \"LiberNT\"\r\n"
    "Disk = \"LiberNT Installation Media\"\r\n"
    "HdAudio.DeviceDesc = \"High Definition Audio Controller\"\r\n"
    "HdAudBus.ServiceDesc = \"High Definition Audio Bus Driver\"\r\n";

static BOOL
WriteTestFile(PCWSTR Path, const char *Content, DWORD Length)
{
    HANDLE File;
    DWORD Written = 0;
    BOOL Result;

    File = CreateFileW(Path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (File == INVALID_HANDLE_VALUE)
        return FALSE;
    Result = WriteFile(File, Content, Length, &Written, NULL) && Written == Length;
    CloseHandle(File);
    return Result;
}

static BOOL
MultiSzHasId(PCWSTR List, DWORD Bytes, PCWSTR Hwid)
{
    PCWSTR P = List;
    DWORD Used;

    while (Bytes >= sizeof(WCHAR) && *P)
    {
        if (!_wcsicmp(P, Hwid))
            return TRUE;
        Used = (lstrlenW(P) + 1) * sizeof(WCHAR);
        P = (PCWSTR)((PBYTE)P + Used);
        Bytes -= Used;
    }
    return FALSE;
}

static BOOL
DeviceWithIdPresent(PCWSTR Hwid)
{
    SP_DEVINFO_DATA Data = { sizeof(Data) };
    WCHAR Ids[512];
    HDEVINFO Set;
    BOOL Found = FALSE;
    DWORD Index, Size;

    Set = SetupDiGetClassDevsW(NULL, NULL, NULL, DIGCF_PRESENT | DIGCF_ALLCLASSES);
    if (Set == INVALID_HANDLE_VALUE)
        return FALSE;
    for (Index = 0; SetupDiEnumDeviceInfo(Set, Index, &Data); Index++)
    {
        if (SetupDiGetDeviceRegistryPropertyW(Set, &Data, SPDRP_HARDWAREID, NULL, (BYTE *)Ids,
                                             sizeof(Ids), &Size) &&
            MultiSzHasId(Ids, Size, Hwid))
        {
            Found = TRUE;
            break;
        }
        if (SetupDiGetDeviceRegistryPropertyW(Set, &Data, SPDRP_COMPATIBLEIDS, NULL, (BYTE *)Ids,
                                             sizeof(Ids), &Size) &&
            MultiSzHasId(Ids, Size, Hwid))
        {
            Found = TRUE;
            break;
        }
    }
    SetupDiDestroyDeviceInfoList(Set);
    return Found;
}

static BOOL
RegisterHdDevice(PCWSTR DevInstId, PCWSTR Hwid)
{
    SP_DEVINFO_DATA Data = { sizeof(Data) };
    WCHAR HwidList[64];
    HDEVINFO Set;
    DWORD Length, Error;
    BOOL Registered;

    Length = lstrlenW(Hwid);
    if (Length >= ARRAYSIZE(HwidList) - 2)
        return FALSE;
    lstrcpynW(HwidList, Hwid, Length + 1);
    HwidList[Length + 1] = UNICODE_NULL;

    Set = SetupDiCreateDeviceInfoList(&SystemClass, NULL);
    if (Set == INVALID_HANDLE_VALUE)
        return FALSE;
    Registered = SetupDiCreateDeviceInfoW(Set, DevInstId, &SystemClass, NULL, NULL, DICD_GENERATE_ID, &Data) &&
                 SetupDiSetDeviceRegistryPropertyW(Set, &Data, SPDRP_HARDWAREID, (const BYTE *)HwidList,
                                                   (Length + 2) * sizeof(WCHAR)) &&
                 SetupDiCallClassInstaller(DIF_REGISTERDEVICE, Set, &Data);
    Error = GetLastError();
    SetupDiDestroyDeviceInfoList(Set);
    SetLastError(Error);
    return Registered;
}

static BOOL
FindHdDevice(PCWSTR Prefix, HDEVINFO *Set, SP_DEVINFO_DATA *Data)
{
    WCHAR InstanceId[200]; /* MAX_DEVICE_ID_LEN of the Windows SDK setupapi.h */
    DWORD Index, PrefixLen = lstrlenW(Prefix);

    *Set = SetupDiGetClassDevsW(&SystemClass, NULL, NULL, 0);
    if (*Set == INVALID_HANDLE_VALUE)
        return FALSE;
    Data->cbSize = sizeof(*Data);
    for (Index = 0; SetupDiEnumDeviceInfo(*Set, Index, Data); Index++)
    {
        if (SetupDiGetDeviceInstanceIdW(*Set, Data, InstanceId, ARRAYSIZE(InstanceId), NULL) &&
            _wcsnicmp(InstanceId, Prefix, PrefixLen) == 0)
        {
            return TRUE;
        }
    }
    SetupDiDestroyDeviceInfoList(*Set);
    *Set = INVALID_HANDLE_VALUE;
    return FALSE;
}

static VOID
RemoveHdDevices(PCWSTR Prefix)
{
    SP_DEVINFO_DATA Data;
    HDEVINFO Set;

    while (FindHdDevice(Prefix, &Set, &Data))
    {
        SetupDiCallClassInstaller(DIF_REMOVE, Set, &Data);
        SetupDiDestroyDeviceInfoList(Set);
    }
}

static VOID
GetDeviceService(PCWSTR Prefix, PWSTR Service, DWORD Count)
{
    SP_DEVINFO_DATA Data;
    HDEVINFO Set;
    DWORD Type;

    Service[0] = UNICODE_NULL;
    if (!FindHdDevice(Prefix, &Set, &Data))
        return;
    SetupDiGetDeviceRegistryPropertyW(Set, &Data, SPDRP_SERVICE, &Type, (BYTE *)Service,
                                      (Count - 1) * sizeof(WCHAR), NULL);
    Service[Count - 1] = UNICODE_NULL;
    SetupDiDestroyDeviceInfoList(Set);
}

static VOID
CheckMatch(PCWSTR InfPath, PCWSTR Hwid, PCWSTR Prefix, BOOL Expected, PCWSTR ExpectedService, int Line)
{
    WCHAR Service[64];
    BOOL Reboot = FALSE, Ret;
    DWORD Error;

    SetLastError(0xdeadbeef);
    Ret = UpdateDriverForPlugAndPlayDevicesW(NULL, Hwid, InfPath, INSTALLFLAG_FORCE, &Reboot);
    Error = GetLastError();
    ok_(__FILE__, Line)(Ret == Expected, "UpdateDriverForPlugAndPlayDevicesW(%ls, %ls) returned %d (error %lu), expected %d\n",
                        Hwid, InfPath, Ret, Error, Expected);
    if (!Expected)
        ok_(__FILE__, Line)(Error == ERROR_NO_MORE_ITEMS, "error %lu, expected %lu\n", Error,
                            (DWORD)ERROR_NO_MORE_ITEMS);
    GetDeviceService(Prefix, Service, ARRAYSIZE(Service));
    ok_(__FILE__, Line)(!wcscmp(Service, ExpectedService), "service '%ls', expected '%ls'\n", Service, ExpectedService);
}

static VOID
UninstallPackage(PCWSTR Path)
{
    WCHAR Published[MAX_PATH] = L"";
    PWSTR Name;

    if (!SetupCopyOEMInfW(Path, NULL, SPOST_NONE, SP_COPY_NOOVERWRITE, Published, ARRAYSIZE(Published), NULL, NULL) &&
        GetLastError() != ERROR_FILE_EXISTS)
        return;
    Name = wcsrchr(Published, L'\\');
    if (Name)
        SetupUninstallOEMInfW(Name + 1, SUOI_FORCEDELETE, NULL);
}

START_TEST(HdAudioIdMatching)
{
    WCHAR Dir[MAX_PATH], Orig[MAX_PATH], Upd[MAX_PATH], Sys[MAX_PATH], SysFile[MAX_PATH], HdaSys[MAX_PATH];
    WCHAR ServiceA[64], ServiceB[64];
    DWORD Length;

    /* The two embedded INFs must differ exactly in the tested ID, the way the change does;
     * the updated one also declares a catalog, the condition for a third-party copy of it
     * to enter the driver store at all (SetupCopyOEMInfW, ERROR_NO_CATALOG_FOR_OEM_INF) */
    ok(!strstr(OriginalInf, "DEV_7A50"), "the original INF unexpectedly binds DEV_7A50\n");
    ok(strstr(UpdatedInf, "DEV_7A50&CC_0401") != NULL, "the updated INF lacks the DEV_7A50 binding\n");
    ok(!strstr(UpdatedInf, "DEV_7A51"), "the updated INF must not bind DEV_7A51\n");
    ok(strstr(UpdatedInf, "CatalogFile = lnthdupd.cat") != NULL, "the updated INF lacks the catalog directive\n");
    ok(!strstr(OriginalInf, "CatalogFile"), "the original INF must not declare a catalog\n");

    RemoveHdDevices(L"ROOT\\LNTNEWDEVHD");
    if (DeviceWithIdPresent(HD_HWID) || DeviceWithIdPresent(NEIGH_HWID))
    {
        skip("A controller with the tested PCI ID is present, the test must not touch it\n");
        return;
    }

    Length = GetSystemDirectoryW(Sys, ARRAYSIZE(Sys));
    ok(Length != 0, "GetSystemDirectoryW failed: %lu\n", GetLastError());
    if (!Length)
        return;
    wsprintfW(SysFile, L"%s\\drivers\\hdaudbus.sys", Sys);

    GetTempPathW(ARRAYSIZE(Dir), Dir);
    lstrcatW(Dir, L"lntnewdevhd");
    CreateDirectoryW(Dir, NULL);
    wsprintfW(HdaSys, L"%s\\hdaudbus.sys", Dir);
    if (!CopyFileW(SysFile, HdaSys, FALSE))
    {
        skip("No hdaudbus.sys in %ls (error %lu)\n", SysFile, GetLastError());
        RemoveDirectoryW(Dir);
        return;
    }
    wsprintfW(Orig, L"%s\\lnthdorig.inf", Dir);
    wsprintfW(Upd, L"%s\\lnthdupd.inf", Dir);
    ok(WriteTestFile(Orig, OriginalInf, sizeof(OriginalInf) - 1), "Writing the original INF failed: %lu\n", GetLastError());
    ok(WriteTestFile(Upd, UpdatedInf, sizeof(UpdatedInf) - 1), "Writing the updated INF failed: %lu\n", GetLastError());

    if (!RegisterHdDevice(L"LNTNEWDEVHDA", HD_HWID) || !RegisterHdDevice(L"LNTNEWDEVHDB", NEIGH_HWID))
    {
        if (GetLastError() == ERROR_ACCESS_DENIED)
            skip("Creating devices needs an administrator\n");
        else
            ok(0, "Creating the test devices failed: %lu\n", GetLastError());
    }
    else
    {
        /* Devices the installer may have bound on registration keep whatever they had */
        GetDeviceService(L"ROOT\\LNTNEWDEVHDA", ServiceA, ARRAYSIZE(ServiceA));
        GetDeviceService(L"ROOT\\LNTNEWDEVHDB", ServiceB, ARRAYSIZE(ServiceB));

        CheckMatch(Orig, HD_HWID, L"ROOT\\LNTNEWDEVHDA", FALSE, ServiceA, __LINE__);
        CheckMatch(Orig, NEIGH_HWID, L"ROOT\\LNTNEWDEVHDB", FALSE, ServiceB, __LINE__);
        CheckMatch(Upd, NEIGH_HWID, L"ROOT\\LNTNEWDEVHDB", FALSE, ServiceB, __LINE__);
        CheckMatch(Upd, HD_HWID, L"ROOT\\LNTNEWDEVHDA", TRUE, L"HDAudBus", __LINE__);
    }

    UninstallPackage(Upd);
    RemoveHdDevices(L"ROOT\\LNTNEWDEVHD");
    DeleteFileW(Orig);
    DeleteFileW(Upd);
    DeleteFileW(HdaSys);
    RemoveDirectoryW(Dir);
}
