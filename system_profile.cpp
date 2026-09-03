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
