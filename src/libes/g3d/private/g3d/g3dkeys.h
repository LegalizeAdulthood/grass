int G3d_keyGetInt(struct Key_Value *keys, const char *key, int *i);
int G3d_keyGetDouble(struct Key_Value *keys, const char *key, double *d);
int G3d_keyGetString(struct Key_Value *keys, const char *key, char **returnStr);
int G3d_keyGetValue(struct Key_Value *keys, const char *key,
                    const char *val1, const char *val2, int result1,
                    int result2, int *resultVar);

int G3d_keySetInt(struct Key_Value *keys, const char *key, int *i);
int G3d_keySetDouble(struct Key_Value *keys, const char *key, double *d);
int G3d_keySetString(struct Key_Value *keys, const char *key, char **keyValStr);
int G3d_keySetValue(struct Key_Value *keys, const char *key,
                    const char *val1, const char *val2, int keyval1,
                    int keyval2, int *keyvalVar);
