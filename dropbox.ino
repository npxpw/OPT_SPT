// ประกาศตัวแปรและฟังก์ชันก่อนใช้งาน
SemaphoreHandle_t dropbox_mutex;

void DropBoxLoop(void *pvParameters);
void cubeDrop(byte channel, char slot);
void cubeDropLeft(char slot);
void cubeDropRight(char slot);
