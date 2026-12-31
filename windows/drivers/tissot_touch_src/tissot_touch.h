#pragma once

#include <ntddk.h>
#include <wdf.h>
#include <spb.h>
#include <ntstrsafe.h>
#define RESHUB_USE_HELPER_ROUTINES
#include <reshub.h>

#ifndef DECLARE_UNICODE_STRING_SIZE
#define DECLARE_UNICODE_STRING_SIZE(_var, _size) \
    WCHAR _var ## _buffer[_size]; \
    UNICODE_STRING _var = { 0, (_size) * sizeof(WCHAR), _var ## _buffer }
#endif

#define FTS_I2C_ADDR            0x38
#define FTS_REG_TD_STATUS       0x02
#define FTS_REG_TOUCH_DATA      0x03
#define FTS_MAX_TOUCH_POINTS    10
#define FTS_TOUCH_ENTRY_SIZE    6

typedef struct _FTS_TOUCH_POINT {
    BOOLEAN Valid;
    UCHAR   Id;
    USHORT  X;
    USHORT  Y;
} FTS_TOUCH_POINT, *PFTS_TOUCH_POINT;

typedef struct _DEVICE_CONTEXT {
    WDFDEVICE       Device;
    WDFIOTARGET     I2cTarget;
    LARGE_INTEGER   I2cConnectionId;
    WDFINTERRUPT    Interrupt;
    WDFWAITLOCK     I2cLock;
    BOOLEAN         HasI2cConnection;
} DEVICE_CONTEXT, *PDEVICE_CONTEXT;

WDF_DECLARE_CONTEXT_TYPE_WITH_NAME(DEVICE_CONTEXT, GetDeviceContext)

DRIVER_INITIALIZE DriverEntry;
EVT_WDF_DRIVER_DEVICE_ADD TissotEvtDeviceAdd;
EVT_WDF_DEVICE_PREPARE_HARDWARE TissotEvtDevicePrepareHardware;
EVT_WDF_DEVICE_RELEASE_HARDWARE TissotEvtDeviceReleaseHardware;
EVT_WDF_INTERRUPT_ISR TissotEvtInterruptIsr;
EVT_WDF_INTERRUPT_DPC TissotEvtInterruptDpc;

NTSTATUS FtsReadRegisters(
    _In_ PDEVICE_CONTEXT DevCtx,
    _In_ UCHAR RegAddr,
    _Out_writes_bytes_(Length) PUCHAR Buffer,
    _In_ ULONG Length
);

NTSTATUS FtsReadTouchPoints(
    _In_ PDEVICE_CONTEXT DevCtx,
    _Out_writes_(FTS_MAX_TOUCH_POINTS) PFTS_TOUCH_POINT Points,
    _Out_ PUCHAR TouchCount
);
