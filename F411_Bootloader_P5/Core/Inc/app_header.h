/*
 * app_header.h
 *
 *  Created on: Jan 8, 2026
 *      Author: ThuongNN
 */

#ifndef INC_APP_HEADER_H_
#define INC_APP_HEADER_H_

#define APP_MAGIC_NUMBER	0xFEDCBAFE

typedef struct
{
	uint32_t ota_flag;
    uint32_t magic;
    uint32_t size;      // application size in bytes
    uint32_t crc;       // CRC32 of application
    uint32_t version;
} app_header_t;

#endif /* INC_APP_HEADER_H_ */
