#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include <string>

#include "system_profile.h"

static void make_directory(const std::string &path)
{
	if (mkdir(path.c_str(), 0700) && errno != EEXIST)
	{
		perror(path.c_str());
		exit(1);
	}
}

static void write_text(const std::string &path, const char *value)
{
	FILE *file = fopen(path.c_str(), "w");
	assert(file);
	fputs(value, file);
	fclose(file);
}

int main()
{
	char root[] = "/tmp/mister-system-profile-XXXXXX";
	assert(mkdtemp(root));
	std::string device = std::string(root) + "/1-1";
	make_directory(device);
	write_text(device + "/idVendor", "16D0\n");
	write_text(device + "/idProduct", "14F7\n");
	setenv("MISTER_USB_SYSFS_ROOT", root, 1);
	assert(system_profile_hardware_present(0x16d0, 0x14f7));
	assert(!system_profile_hardware_present(0x16d0, 0x1460));
	assert(!system_profile_hardware_present(0, 0x14f7));
	puts("system profile identity test passed");
	return 0;
}
