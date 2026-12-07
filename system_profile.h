#ifndef SYSTEM_PROFILE_H
#define SYSTEM_PROFILE_H

#include <stdint.h>

bool system_profile_hardware_present(uint16_t vid, uint16_t pid);
bool system_profile_parse_usb_section(const char *section, uint16_t *vid, uint16_t *pid);
bool system_profile_section_matches(const char *section, uint16_t *matched_vid = 0, uint16_t *matched_pid = 0);

#endif
