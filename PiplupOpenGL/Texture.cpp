#include "Texture.h"

#include <windows.h>

#include <cstdio>
#include <vector>

GLuint loadTextureFromBitmapResource(int resourceId) {
    HINSTANCE hInstance = GetModuleHandle(nullptr);

    HBITMAP hBitmap = static_cast<HBITMAP>(LoadImage(
        hInstance,
        MAKEINTRESOURCE(resourceId),
        IMAGE_BITMAP,
        0,
        0,
        LR_CREATEDIBSECTION
    ));

    if (hBitmap == nullptr) {
        std::printf("Failed to load bitmap resource. Resource ID: %d\n", resourceId);
        return 0;
    }

    BITMAP bitmap{};
    if (GetObject(hBitmap, sizeof(BITMAP), &bitmap) == 0) {
        std::printf("GetObject failed for bitmap resource.\n");
        DeleteObject(hBitmap);
        return 0;
    }

    const int width = bitmap.bmWidth;
    const int height = bitmap.bmHeight;
    const int bitsPerPixel = bitmap.bmBitsPixel;
    const int bytesPerPixel = bitsPerPixel / 8;

    if (width <= 0 || height <= 0 || bitmap.bmBits == nullptr) {
        std::printf("Invalid bitmap resource data.\n");
        DeleteObject(hBitmap);
        return 0;
    }

    if (bitsPerPixel != 24 && bitsPerPixel != 32) {
        std::printf("Unsupported bitmap format: %d bpp. Use 24-bit or 32-bit BMP.\n", bitsPerPixel);
        DeleteObject(hBitmap);
        return 0;
    }

    const int sourceStride = ((width * bytesPerPixel + 3) / 4) * 4;
    auto* source = static_cast<unsigned char*>(bitmap.bmBits);
    std::vector<unsigned char> rgb(width * height * 3);

    for (int y = 0; y < height; ++y) {
        const int srcY = height - 1 - y;

        for (int x = 0; x < width; ++x) {
            const int srcIndex = srcY * sourceStride + x * bytesPerPixel;
            const int dstIndex = (y * width + x) * 3;

            // 양쪽 끝 5픽셀 파란색으로 덮기
            if (x < 20 || x >= width - 20) {
                rgb[dstIndex + 0] = 36;   // R
                rgb[dstIndex + 1] = 113;  // G
                rgb[dstIndex + 2] = 213;  // B
            }
            else {
                rgb[dstIndex + 0] = source[srcIndex + 2];
                rgb[dstIndex + 1] = source[srcIndex + 1];
                rgb[dstIndex + 2] = source[srcIndex + 0];
            }
        }
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        width,
        height,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        rgb.data()
    );

    glBindTexture(GL_TEXTURE_2D, 0);
    DeleteObject(hBitmap);

    return textureId;
}
