#include "system_profile.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

namespace
{
	bool read_attribute(const char *directory, const char *name, char *value, size_t size)
	{
		char path[4096];
		int length = snprintf(path, sizeof(path), "%s/%s", directory, name);
		if (length < 0 || (size_t)length >= sizeof(path)) return false;
		FILE *file = fopen(path, "r");
		if (!file) return false;
		bool read = fgets(value, (int)size, file) != 0;
		fclose(file);
		if (read) value[strcspn(value, "\r\n")] = 0;
		return read;
	}
}

bool system_profile_hardware_present(uint16_t vid, uint16_t pid)
{
	if (!vid || !pid) return false;
	const char *root = getenv("MISTER_USB_SYSFS_ROOT");
	if (!root || !*root) root = "/sys/bus/usb/devices";
	DIR *devices = opendir(root);
	if (!devices) return false;

	char expected_vid[5];
	char expected_pid[5];
	snprintf(expected_vid, sizeof(expected_vid), "%04x", vid);
	snprintf(expected_pid, sizeof(expected_pid), "%04x", pid);
	bool found = false;
	struct dirent *entry;
	while (!found && (entry = readdir(devices)))
	{
		if (entry->d_name[0] == '.') continue;
		char directory[4096];
		int length = snprintf(directory, sizeof(directory), "%s/%s", root, entry->d_name);
		if (length < 0 || (size_t)length >= sizeof(directory)) continue;
		char actual_vid[16];
		char actual_pid[16];
		found = read_attribute(directory, "idVendor", actual_vid, sizeof(actual_vid)) &&
			read_attribute(directory, "idProduct", actual_pid, sizeof(actual_pid)) &&
			!strcasecmp(expected_vid, actual_vid) && !strcasecmp(expected_pid, actual_pid);
	}
	closedir(devices);
	return found;
}

namespace
{
	bool parse_usb_hex_id(const char *begin, const char *end, uint16_t *out)
	{
		if (!begin || !end || begin >= end) return false;
		if (end - begin >= 2 && begin[0] == '0' && (begin[1] == 'x' || begin[1] == 'X'))
		{
			begin += 2;
		}
		if (begin >= end || end - begin > 4) return false;

		uint32_t value = 0;
		for (const char *p = begin; p < end; ++p)
		{
			char c = *p;
			uint32_t digit = 0;
			if (c >= '0' && c <= '9') digit = (uint32_t)(c - '0');
			else if (c >= 'a' && c <= 'f') digit = (uint32_t)(c - 'a' + 10);
			else if (c >= 'A' && c <= 'F') digit = (uint32_t)(c - 'A' + 10);
			else return false;
			value = (value << 4) | digit;
		}

		if (!value || value > 0xFFFF) return false;
		if (out) *out = (uint16_t)value;
		return true;
	}
}

bool system_profile_parse_usb_section(const char *section, uint16_t *vid, uint16_t *pid)
{
	if (!section) return false;
	const char *colon = strchr(section, ':');
	if (!colon || strchr(colon + 1, ':')) return false;

	uint16_t parsed_vid = 0;
	uint16_t parsed_pid = 0;
	if (!parse_usb_hex_id(section, colon, &parsed_vid) ||
		!parse_usb_hex_id(colon + 1, section + strlen(section), &parsed_pid))
	{
		return false;
	}

	if (vid) *vid = parsed_vid;
	if (pid) *pid = parsed_pid;
	return true;
}

bool system_profile_section_matches(const char *section, uint16_t *matched_vid, uint16_t *matched_pid)
{
	uint16_t vid = 0;
	uint16_t pid = 0;
	if (!system_profile_parse_usb_section(section, &vid, &pid)) return false;
	if (!system_profile_hardware_present(vid, pid)) return false;
	if (matched_vid) *matched_vid = vid;
	if (matched_pid) *matched_pid = pid;
	return true;
}
