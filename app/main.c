#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <taihen.h>
#include <vitasdk.h>

#include "fpkg.h"
#include "io.h"
#include "main.h"

static app_settings G_APP_SETTINGS = { DEFAULT_RIF_LOCATION, DEFAULT_PKG_LOCATION };

void save_settings() {
	write_file(SETTINGS_SAVE_LOCATION, &G_APP_SETTINGS, sizeof(G_APP_SETTINGS));
}

void load_settigs() {
	if(file_exist(SETTINGS_SAVE_LOCATION)) {
		read_file(SETTINGS_SAVE_LOCATION, &G_APP_SETTINGS, sizeof(G_APP_SETTINGS));
	}
}

int main(const char* arguments) {
	EnableDevPackages();
	SetHost0PackageDir(G_APP_SETTINGS.PKG_INSTALL_LOCATION);
	EnableFPkgInstallerQAF();
	return 0;
}
