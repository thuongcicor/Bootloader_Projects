/*
 * bl_ota.h
 *
 *  Created on: Jan 24, 2026
 *      Author: ThuongNN
 */

#ifndef INC_BL_OTA_H_
#define INC_BL_OTA_H_

uint32_t flash_read_ota_flag(void);
int check_ota_request (void);
void clear_ota_flag(void);

#endif /* INC_BL_OTA_H_ */
