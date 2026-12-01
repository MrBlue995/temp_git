#ifndef ARINC429IF_H
#define ARINC429IF_H

#define MAX_DESCRIPTION_CHAR 64
#define MAX_CHANNEL          32

// ---------- CHANNEL ----------
enum eChannelSpeed {
    CHANNEL_SPEED_LOW,
    CHANNEL_SPEED_HIGH,
};

enum eChannelParity {
    CHANNEL_PARITY_DISABLE,
    CHANNEL_PARITY_ENABLE,
};

enum eChannelType {
    CHANNEL_TYPE_DISABLE,
    CHANNEL_TYPE_RX,
    CHANNEL_TYPE_TX,
};

// Channel configuration
typedef struct{
	unsigned int        id;
    unsigned int        frame_time;
    enum eChannelSpeed  speed;
    enum eChannelParity parity;
    enum eChannelType   type;
}	tChannelConf;

// Channel configuration list
typedef struct{
    unsigned int channels_num;
    tChannelConf channels[32];
}	tChannelConfList;

// Frme TX result
typedef struct{
    unsigned int frame_count;
}	tTXResult;

// Channel TX result
typedef struct{
    unsigned int results_num;
	tTXResult *results;
}	tChannelTXResult;

// ---------- FRAME ----------
// Frame
typedef struct{
	unsigned int  id;
    char          description[MAX_DESCRIPTION_CHAR];
    unsigned int  WORD; // Complete word
}	tFrame;

// Frame list
typedef struct{
	unsigned int  frames_num;
	tFrame        *frames;
}	tFrameList;

// ---------- MINOR FRAME ----------
// Minor Frame Item
typedef struct{
	unsigned int  frame_id; // value of the tFrame.id
}	tMinorFrameItem;

// Minor Frame
typedef struct{
	unsigned int    id;
    unsigned int    frame_item_num;
	tMinorFrameItem *frame_item;
}	tMinorFrame;

// ---------- MAJOR FRAME ----------
// Major Frame
typedef struct{
	unsigned char channel_id;
    unsigned int  frame_time;
    unsigned int  minor_frames_num;
	tMinorFrame   minorFrames[1];
}	tMajorFrame;

// ---------- SCHEDULER ----------
// Scheduler Frame
typedef struct{
    unsigned int  major_frames_num;
	tMajorFrame   majorFrames[32];
}	tSchedulerFrame;


// Get error string from function return error code
char* getErrorStringArinc429(int);

// Init/close interface
int initArinc429(unsigned char*);
int closeArinc429(unsigned char);

// Send single frame
int sendSingleFrame(unsigned char, tChannelConfList, unsigned char, tFrameList, tMinorFrame, unsigned int*);

// Start/stop Scheduler
int startScheduler(unsigned char, tSchedulerFrame, tChannelConfList, tFrameList);
int stopScheduler(unsigned char, tSchedulerFrame, tChannelConfList, tChannelTXResult);

// Start/stop monitoring (and get monitor data function prototype)
typedef void (*callbackRxDataWord)(unsigned char channelId, unsigned int dataWord);
int startMonitoring(unsigned char, tChannelConfList, callbackRxDataWord);
int stopMonitoring(unsigned char, tChannelConfList, unsigned int*);

#endif
