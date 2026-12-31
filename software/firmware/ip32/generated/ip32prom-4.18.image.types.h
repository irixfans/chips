/* Generated from the facts of this image by promkit publish. Edit the facts, not this file. */
/* Types for the prototypes and data of the O2 PROM 4.18 routines.
 *
 * Names follow the ARC specification 1.2 (its firmware interface chapter) and C. COMPONENT is laid out: AddChild copies
 * 0x24 bytes and reads Version and Revision as halfwords. The other ARC structures have no fields checked yet. */

typedef signed char CHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
typedef int LONG;
typedef unsigned int ULONG;

/* ARC enumerations, passed and returned as 32-bit values. */
typedef ULONG OPENMODE;
typedef ULONG SEEKMODE;
typedef ULONG MOUNTOPERATION;
typedef ULONG CONFIGTYPE;
typedef ULONG MEMORYTYPE;

struct _COMPONENT {
    ULONG Class;
    CONFIGTYPE Type;
    ULONG Flags;
    USHORT Version;
    USHORT Revision;
    ULONG Key;
    ULONG AffinityMask;
    ULONG ConfigurationDataSize;
    ULONG IdentifierLength;
    CHAR *Identifier;
};
typedef struct _COMPONENT COMPONENT;
struct _MEMORYDESCRIPTOR;
typedef struct _MEMORYDESCRIPTOR MEMORYDESCRIPTOR;
struct _TIMEINFO;
typedef struct _TIMEINFO TIMEINFO;
struct _DIRECTORYENTRY;
typedef struct _DIRECTORYENTRY DIRECTORYENTRY;
struct _FILEINFORMATION;
typedef struct _FILEINFORMATION FILEINFORMATION;
struct _SYSTEMID;
typedef struct _SYSTEMID SYSTEMID;

/* One plucked-string voice of a boot tune; start counts 4-byte units of the mix buffer. */
struct tune_voice {
    ULONG delay_length;
    ULONG sample_count;
    ULONG start;
    float peak;
    float loss;
    float previous_weight;
    float current_weight;
    float allpass;
};

/* DMA structures, at the offsets of the big-endian PROM's memory. Through the 0x40000000 bus window the chip's
 * byte k is memory byte k ^ 3; what the window does under a little-endian CPU is unknown. */

/* AIC-7880 command block, the 32 bytes at 0xc into the driver's request record. The chip fetches the first 28. */
struct aic7880_scb {
    UCHAR sg_count;
    UCHAR cdb_length;
    UCHAR control;
    UCHAR target_lun;
    ULONG sg_address;
    ULONG cdb_address;
    UCHAR offshoot;
    UCHAR next;
    UCHAR chain_flags;
    UCHAR target_status;
    ULONG residual_count;
    ULONG reserved;
    ULONG data_address;
    UCHAR host_status;
    UCHAR transfer_length[3];
};

/* One scatter/gather element. Bit 31 of length marks the last one, bits 23:0 count bytes. */
struct aic7880_sg {
    ULONG address;
    ULONG length;
};

/* The command block pointer array, indexed by command block number. */
struct aic7880_scb_pointers {
    ULONG scb_address[16];
};

/* The completion queue: 64 four-byte slots, 256-byte aligned, one byte written per completion. 0xff is empty. */
struct aic7880_completion_queue {
    UCHAR scb_number[256];
};

/* SCSI command bytes, reached through the bus window at 0, which keeps byte order. */
struct aic7880_cdb {
    UCHAR bytes[12];
};

/* One entry of a GBE tile list: bits 31:16 of the physical address of a 64 KiB tile. */
struct gbe_tile_entry {
    USHORT tile;
};

/* A flash segment's header, read in place from the flash part. The sixteen words sum to zero. */
struct shdr_header {
    ULONG reserved[2];
    ULONG magic;
    ULONG length;
    UCHAR name_length;
    UCHAR version_length;
    UCHAR segment_type;
    UCHAR pad13;
    UCHAR name[32];
    UCHAR version[8];
    ULONG checksum;
};

/* The AIC-7880 driver's records. Members named for an offset (byte17) have no known meaning. */

/* The 0x58-byte request record allocsubchannel_810194e4 makes for one target and LUN. */
struct adp_request {
    UCHAR tag;
    UCHAR pad1[3];
    struct adp_adapter *adapter;
    UCHAR state[4];
    struct aic7880_scb scb;
    struct aic7880_sg sense_sg;
    ULONG sense_sg_address;
    ULONG sense_data_address;
    struct aic7880_cdb cdb;
    UCHAR negotiation[5];
    UCHAR pad4d[7];
    void *scsi_request;
};

/* The 0xe8-byte command block state init_cfp_struct mallocs and Ph_init_hsp_struct fills. */
struct adp_hsp {
    struct aic7880_scb_pointers *scb_pointers;
    struct aic7880_completion_queue *completion_queue;
    void *queue_buffer;
    ULONG word0c;
    ULONG word10;
    UCHAR pad14[2];
    UCHAR byte16;
    UCHAR byte17;
    UCHAR byte18;
    UCHAR byte19;
    UCHAR done_count;
    UCHAR byte1b;
    struct adp_request *requests[16];
    UCHAR slot_numbers[16];
    UCHAR done_slots[88];
    void *op_c4;
    void *op_c8;
    void *op_cc;
    void *op_abort_active;
    void *op_set_target_regs;
    void *op_set_slot_regs;
    void *op_request_sense;
    void *op_enqueue;
    void *op_init_slot;
};

/* The 0x6c-byte structure init_adapter makes per controller. */
struct adp_adapter {
    USHORT device_id;
    UCHAR byte02;
    UCHAR pci_slot;
    ULONG register_base;
    UCHAR pad08[8];
    UCHAR flags[4];
    USHORT half14;
    UCHAR pad16;
    UCHAR byte17;
    UCHAR pad18;
    UCHAR byte19;
    UCHAR pad1a[8];
    UCHAR byte22;
    UCHAR byte23;
    UCHAR target_flags[16];
    UCHAR bytes34[2];
    USHORT half36;
    struct adp_hsp *hsp;
    ULONG hsp_physical;
    UCHAR pad40[2];
    USHORT half42;
    USHORT half44;
    USHORT target_count;
    UCHAR pad48[36];
};

/* The 0x638-byte structure adp78attach makes per controller: init_adapter gives it the 4 KiB scatter/gather list. */
struct adp_unit {
    UCHAR slot;
    UCHAR scsi_id;
    UCHAR byte02;
    UCHAR byte03;
    UCHAR pci_slot;
    UCHAR pad05[3];
    ULONG flags;
    struct aic7880_sg *sg_list;
    void *messages;
    struct adp_adapter *adapter;
    ULONG register_base;
    ULONG pci_handle;
    ULONG timeout;
    void *current_command;
    void *scsi_requests[128];
    struct adp_request *requests[128];
    void *inquiry_buffers[128];
    UCHAR pad628[16];
};
typedef unsigned int undefined4;
