#include "Texture.h"

#include <windows.h>

#include <cstdlib>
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

    const int sourceStride = std::abs(bitmap.bmWidthBytes);
    auto* source = static_cast<unsigned char*>(bitmap.bmBits);

    // BMP 왼쪽 끝에 남아 있는 검은 띠(세로줄) 텍스처에서 제외
    // 구의 u=0/u=1 seam에서 BMP 좌우 끝이 만남
    // -> 검은색이 남아 있는 왼쪽 영역을 아예 읽지 않게 함
    const int cropLeft = 20;
    const int cropRight = 0;

    const int textureWidth = width - cropLeft - cropRight;
    std::vector<unsigned char> rgb(textureWidth * height * 3);

    for (int y = 0; y < height; ++y) {
        const int srcY = height - 1 - y;

        for (int x = 0; x < textureWidth; ++x) {
            const int srcX = x + cropLeft;

            const int srcIndex = srcY * sourceStride + srcX * bytesPerPixel;
            const int dstIndex = (y * textureWidth + x) * 3;

            // BMP는 BGR 순서로 저장되므로 OpenGL용 RGB 순서로 복사
            rgb[dstIndex + 0] = source[srcIndex + 2]; // R
            rgb[dstIndex + 1] = source[srcIndex + 1]; // G
            rgb[dstIndex + 2] = source[srcIndex + 0]; // B
        }
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
   
    // rgb 배열은 padding 없이 촘촘하게 저장 -> 1바이트 정렬로 읽게
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        textureWidth,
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