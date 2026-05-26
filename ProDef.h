#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include <afxwin.h>		

#define PMHC_BYTE				0xC1 
#define PMHC_WORD				0xC2 
#define PMHCE_BYTE				0xC3 
#define PMHCE_WORD				0xC4  

#define SET_NUMBERH(x) ( (BYTE)((DWORD)(x)>>(DWORD)8) )
#define SET_NUMBERL(x) ( (BYTE)((DWORD)(x) & 0xFF) )

#define MAKE_NUMBERW(x,y)  ( (WORD)(((BYTE)((y)&0xFF)) |   ((BYTE)((x)&0xFF)<<8 ))  )
#define MAKE_NUMBERDW(x,y) ( (DWORD)(((WORD)((y)&0xFFFF)) | ((WORD)((x)&0xFFFF)<<16))  )

typedef struct
{
	void set ( LPBYTE lpBuf, BYTE head, BYTE size)
	{
		lpBuf[0] = PMHC_BYTE;
		lpBuf[1] = size;
		lpBuf[2] = head;
	};

	void setE ( LPBYTE lpBuf, BYTE head, BYTE size)
	{
		lpBuf[0] = PMHCE_BYTE;
		lpBuf[1] = size;
		lpBuf[2] = head;
	};	

	BYTE c;			
	BYTE size;		
	BYTE headcode;	
} PBMSG_HEAD, *LPPBMSG_HEAD;

typedef struct
{
	void set( LPBYTE lpBuf, BYTE head, int size)
	{
		lpBuf[0] = PMHC_WORD;
		lpBuf[1] = SET_NUMBERH(size);
		lpBuf[2] = SET_NUMBERL(size);
		lpBuf[3] = head;
	};

	void setE( LPBYTE lpBuf, BYTE head, int size)
	{
		lpBuf[0] = PMHCE_WORD;
		lpBuf[1] = SET_NUMBERH(size);
		lpBuf[2] = SET_NUMBERL(size);
		lpBuf[3] = head;
	};

	BYTE c;			
	BYTE sizeH;		
	BYTE sizeL;
	BYTE headcode;	
} PWMSG_HEAD, *LPPWMSG_HEAD;


typedef struct
{
	void set( LPBYTE lpBuf, BYTE head, BYTE sub, BYTE size)
	{
		lpBuf[0] = PMHC_BYTE;
		lpBuf[1] = size;
		lpBuf[2] = head;
		lpBuf[3] = sub;
	};

	BYTE c;			
	BYTE size;		
	BYTE headcode;
	BYTE subcode;	
} PBMSG_HEAD2, * LPPBMSG_HEAD2;

typedef struct
{
	void set(LPBYTE lpBuf, BYTE head, BYTE sub, int size)
	{
		lpBuf[0] = PMHC_WORD;
		lpBuf[1] = SET_NUMBERH(size);
		lpBuf[2] = SET_NUMBERL(size);
		lpBuf[3] = head;
		lpBuf[4] = sub;
	}

	BYTE c;			
	BYTE sizeH;		
	BYTE sizeL;		
	BYTE headcode;
	BYTE subcode;	
} PWMSG_HEAD2, * LPPWMSG_HEAD2;

typedef struct
{
	PBMSG_HEAD	h;
	BYTE		count;
} PBMSG_COUNT, * LPPBMSG_COUNT;


typedef struct
{
	PWMSG_HEAD	h;
	BYTE		count;
} PWMSG_COUNT, * LPPWMSG_COUNT;

typedef struct
{
	PBMSG_HEAD	h;
	BYTE		subcode;
	BYTE		count;
} PBMSGS_COUNT, * LPPBMSGS_COUNT;

struct PMSG_DEFAULT2
{
	PBMSG_HEAD h;
	BYTE subcode;
};
