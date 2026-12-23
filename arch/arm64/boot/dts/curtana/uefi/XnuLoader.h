#ifndef _XNU_LOADER_H_
#define _XNU_LOADER_H_

//
// The boot shim copies everything appended after the UEFI FD to the "XNU Payload"
// region of the device memory map (reserved there: mu-silicium-3.6.patch puts it at
// 0xB0000000 in miatollPkg). This is the address used if that region is ever missing:
// the same 0xB0000000, never 0xF0000000, which on a 4 GB miatoll lies in the stretch
// the kernel and the system image need (xnuloader/loader.c, platform_miatoll).
//
#define XNU_PAYLOAD_DEFAULT_BASE  0xB0000000ULL
#define XNU_PAYLOAD_MAX_SIZE  0x04000000ULL
#define XNU_PAYLOAD_MAGIC     0x50554E58 // "XNUP"

typedef struct {
  UINT32 Magic;
  UINT32 Size;
} XNU_PAYLOAD_HEADER;

// The header is followed by entries; an empty name ends the list.
typedef struct {
  CHAR8  Name[16];
  UINT32 Size;
  UINT32 Reserved;
  // UINT8 Data[Size], padded to 16 bytes
} XNU_PAYLOAD_ENTRY;

// Raw GPT partition that receives the text log (read back from Android).
#define XNU_LOG_PARTITION  L"logdump"

#define XNU_MARKER_MAGIC  0x584E5521 // "XNU!"

VOID
XnuLoaderMain ();

#endif /* _XNU_LOADER_H_ */
