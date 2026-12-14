int largeBuffer[1024];

int* getLargeBuffer() {
    return largeBuffer;
}

int main() {
    return getLargeBuffer()[0];
}
