#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <taihen.h>
#include <vitasdk.h>
#include <psp2/appmgr.h> 

#include "fpkg.h"
#include "io.h"
#include "main.h"
#include "utils.h"
#include "modules.h"
#include "ui.h"
#include "debugScreen.h"
char ver[] = "PackagePatcher";

static app_settings G_APP_SETTINGS = { DEFAULT_RIF_LOCATION, DEFAULT_PKG_LOCATION };

void save_settings() {
	write_file(SETTINGS_SAVE_LOCATION, &G_APP_SETTINGS, sizeof(G_APP_SETTINGS));
}

void vs0rw() {
	int i;
	void *buf = malloc(0x100);
	psvDebugScreenInit();

	for (i = 0; i < 15; i++) {
		vshIoUmount(i * 0x100, 0, 0, 0); // id, force, unk2, unk3 (flags ?)
		vshIoUmount(i * 0x100, 1, 0, 0);
		_vshIoMount(i * 0x100, 0, 2, buf); 
	}
}

int main(const char* arguments) {
	Menu menu;
	int running = 1;
	menu_create(&menu, ver);
	sel_printf(&menu, "Patch DevTool PackageInstaller");
    sel_printf(&menu, "Temporary Patch");
    sel_printf(&menu, "Remove Patch");
    sel_printf(&menu, "Exit");
	menu_draw(&menu);
	 while (running) {
        uint32_t key = get_key(0);
        int needs_refresh = 0;
        if (key == SCE_CTRL_UP) {
            if (menu.selected > 0) {
                menu.selected--;
                needs_refresh = 1;
            }
            sceKernelDelayThread(150000);
        }
        if (key == SCE_CTRL_DOWN) {
            if (menu.selected < menu.option_count - 1) {
                menu.selected++;
                needs_refresh = 1;
            }
            sceKernelDelayThread(150000);
        }
        if (key == SCE_CTRL_CROSS) {
                switch (menu.selected) {
                    case 0:
                        vs0rw();
						CopyFile("vs0:app/NPXS10031/eboot.bin", "vs0:app/NPXS10031/eboot2.bin");
						sceIoRemove("vs0:app/NPXS10031/eboot.bin");
						CopyFile("ux0:app/MIAKIPKG0/eboot_patched.bin", "vs0:app/NPXS10031/eboot.bin");
						scePowerRequestColdReset();
                        needs_refresh = 1;
                        break;
                    case 1:
                        EnableDevPackages();
						SetHost0PackageDir(G_APP_SETTINGS.PKG_INSTALL_LOCATION);
						EnableFPkgInstallerQAF();
                        needs_refresh = 1;
                        break;
                    case 2:
						vs0rw();
                        sceIoRemove("vs0:app/NPXS10031/eboot.bin");
						CopyFile("vs0:app/NPXS10031/eboot2.bin", "vs0:app/NPXS10031/eboot.bin");
						scePowerRequestColdReset();
                        needs_refresh = 1;
                        break;
                    case 3:
                        needs_refresh = 0;
                        break;
                }
            sceKernelDelayThread(150000);
        }
        if (needs_refresh) {
            menu_draw(&menu);
        }
        sceKernelDelayThread(10000);
    }
    menu_destroy(&menu);
    psvDebugScreenClear(COLOR_BLACK);
    psvDebugScreenPrintf("Exiting...\n");
    sceKernelDelayThread(1000000);
    sceKernelExitProcess(0);
    return 0;

}