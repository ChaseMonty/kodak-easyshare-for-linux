#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gphoto2/gphoto2.h>

/* Recursively scan folders on the camera and download all files */
void download_folder(Camera *camera, GPContext *context, const char *folder) {
    CameraList *file_list, *folder_list;
    const char *name;
    int count, i;

    gp_list_new(&file_list);
    gp_list_new(&folder_list);

    /* 1. Download all files in the current directory */
    if (gp_camera_folder_list_files(camera, folder, file_list, context) >= GP_OK) {
        count = gp_list_count(file_list);
        for (i = 0; i < count; i++) {
            gp_list_get_name(file_list, i, &name);
            printf("Downloading: %s/%s\n", folder, name);

            CameraFile *file;
            gp_file_new(&file);

            if (gp_camera_file_get(camera, folder, name, GP_FILE_TYPE_NORMAL, file, context) >= GP_OK) {
                gp_file_save(file, name); // Saves directly to current working directory
            } else {
                fprintf(stderr, "Failed to download %s\n", name);
            }
            gp_file_free(file);
        }
    }

    /* 2. Recurse into subdirectories (e.g., /DCIM/100KODAK) */
    if (gp_camera_folder_list_folders(camera, folder, folder_list, context) >= GP_OK) {
        count = gp_list_count(folder_list);
        for (i = 0; i < count; i++) {
            gp_list_get_name(folder_list, i, &name);
            
            char next_folder[1024];
            if (strcmp(folder, "/") == 0) {
                snprintf(next_folder, sizeof(next_folder), "/%s", name);
            } else {
                snprintf(next_folder, sizeof(next_folder), "%s/%s", folder, name);
            }
            download_folder(camera, context, next_folder);
        }
    }

    gp_list_free(file_list);
    gp_list_free(folder_list);
}

int main() {
    Camera *camera;
    GPContext *context = gp_context_new();

    gp_camera_new(&camera);

    printf("Searching for Kodak EasyShare camera...\n");
    int ret = gp_camera_init(camera, context);
    if (ret < GP_OK) {
        fprintf(stderr, "Error initializing camera: %s\n", gp_result_as_string(ret));
        fprintf(stderr, "Make sure the camera is turned on, plugged in, and not mounted by a file manager.\n");
        gp_camera_free(camera);
        gp_context_unref(context);
        return 1;
    }

    printf("Camera connected! Starting transfer...\n");
    download_folder(camera, context, "/");

    printf("Transfer complete.\n");
    gp_camera_exit(camera, context);
    gp_camera_free(camera);
    gp_context_unref(context);
    return 0;
}
