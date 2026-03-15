#pragma once

int TapOpen(char const *const dev);
void TapClose();

int TapRead(void *buffer, size_t bufferSize);
int TapWrite(void const *const buffer, size_t bufferSize);