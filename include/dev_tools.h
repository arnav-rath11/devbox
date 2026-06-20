#ifndef DEV_TOOLS_H
#define DEV_TOOLS_H
void json_format(const char *path);
void base64_encode_file(const char *path);
void base64_decode_file(const char *path);
void generate_uuid(void);
void time_convert(const char *arg);
void calculator(void);
void unit_converter(void);
void color_preview(const char *hex);
#endif