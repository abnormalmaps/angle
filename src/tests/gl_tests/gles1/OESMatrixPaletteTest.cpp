//
// Copyright 2026 The ANGLE Project Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.
//

// PointParameterTest.cpp: Tests basic usage of GLES1 point parameters.

#include "include/GLES/gl.h"
#include "test_utils/ANGLETest.h"
#include "test_utils/gl_raii.h"

#include "util/random_utils.h"

using namespace angle;

class OESMatrixPaletteTest : public ANGLETest<>
{
  protected:
    OESMatrixPaletteTest()
    {
        setWindowWidth(128);
        setWindowHeight(128);
        setConfigRedBits(8);
        setConfigGreenBits(8);
        setConfigBlueBits(8);
        setConfigAlphaBits(8);
    }
};

TEST_P(OESMatrixPaletteTest, InitialState)
{
    ANGLE_SKIP_TEST_IF(!IsGLExtensionEnabled("GL_OES_matrix_palette"));
    EXPECT_GL_FALSE(glIsEnabled(GL_MATRIX_PALETTE_OES));
    EXPECT_GL_NO_ERROR();
    glEnable(GL_MATRIX_PALETTE_OES);
    EXPECT_GL_NO_ERROR();
    EXPECT_GL_FALSE(glIsEnabled(GL_MATRIX_INDEX_ARRAY_OES));
    EXPECT_GL_NO_ERROR();
    EXPECT_GL_FALSE(glIsEnabled(GL_MATRIX_INDEX_ARRAY_OES));
    EXPECT_GL_NO_ERROR();

    GLint current_palette_matrix = 0;
    glGetIntegerv(GL_CURRENT_PALETTE_MATRIX_OES, &current_palette_matrix);
    EXPECT_GL_NO_ERROR();
    EXPECT_EQ(current_palette_matrix, 0);
    glDisable(GL_MATRIX_PALETTE_OES);
}

TEST_P(OESMatrixPaletteTest, NegativeInvalidValue)
{
    ANGLE_SKIP_TEST_IF(!IsGLExtensionEnabled("GL_OES_matrix_palette"));
    glEnable(GL_MATRIX_PALETTE_OES);
    GLint max_palette_matrices = 0;
    glGetIntegerv(GL_MAX_PALETTE_MATRICES_OES, &max_palette_matrices);
    glCurrentPaletteMatrixOES(-1);
    EXPECT_GL_ERROR(GL_INVALID_VALUE);
    glCurrentPaletteMatrixOES(max_palette_matrices);
    EXPECT_GL_ERROR(GL_INVALID_VALUE);
    glDisable(GL_MATRIX_PALETTE_OES);
}

TEST_P(OESMatrixPaletteTest, NegativeInvalidPointer)
{
    ANGLE_SKIP_TEST_IF(!IsGLExtensionEnabled("GL_OES_matrix_palette"));
    GLubyte ubyte[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    GLfloat flt[]   = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0};
    glEnable(GL_MATRIX_PALETTE_OES);
    GLint max_vertex_units = 0;
    glGetIntegerv(GL_MAX_VERTEX_UNITS_OES, &max_vertex_units);
    glEnableClientState(GL_MATRIX_INDEX_ARRAY_OES);
    glEnableClientState(GL_WEIGHT_ARRAY_OES);
    glMatrixIndexPointerOES(2, GL_FLOAT, 2 * sizeof(GLfloat), flt);
    EXPECT_GL_ERROR(GL_INVALID_ENUM);
    glMatrixIndexPointerOES(max_vertex_units + 1, GL_UNSIGNED_BYTE, 0, ubyte);
    EXPECT_GL_ERROR(GL_INVALID_VALUE);
    glWeightPointerOES(2, GL_UNSIGNED_BYTE, 2, ubyte);
    EXPECT_GL_ERROR(GL_INVALID_ENUM);
    glWeightPointerOES(max_vertex_units + 1, GL_FLOAT, 0, flt);
    EXPECT_GL_ERROR(GL_INVALID_VALUE);
    glDisableClientState(GL_MATRIX_INDEX_ARRAY_OES);
    glDisableClientState(GL_WEIGHT_ARRAY_OES);
    glDisable(GL_MATRIX_PALETTE_OES);
    EXPECT_GL_NO_ERROR();
}

TEST_P(OESMatrixPaletteTest, Getters) {
    GLubyte ubyte[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    GLfloat flt[] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 11.0};
    GLboolean b;
    GLint i;
    void* ptr;
    glGetBooleanv(GL_MATRIX_PALETTE_OES, &b);
    EXPECT_GL_FALSE(b);
    EXPECT_GL_NO_ERROR();
    glEnable(GL_MATRIX_PALETTE_OES);
    glGetBooleanv(GL_MATRIX_PALETTE_OES, &b);
    EXPECT_GL_TRUE(b);
    EXPECT_GL_NO_ERROR();

    // Don't care about specific value, just that the value is gettable
    glGetIntegerv(GL_MAX_PALETTE_MATRICES_OES, &i);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_MAX_VERTEX_UNITS_OES, &i);
    EXPECT_GL_NO_ERROR();

    glCurrentPaletteMatrixOES(1);
    glGetIntegerv(GL_CURRENT_PALETTE_MATRIX_OES, &i);
    EXPECT_EQ(i, 1);
    EXPECT_GL_NO_ERROR();

    glEnableClientState(GL_MATRIX_INDEX_ARRAY_OES);
    glEnableClientState(GL_WEIGHT_ARRAY_OES);

    // Direct pointers
    glMatrixIndexPointerOES(3, GL_UNSIGNED_BYTE, 3, ubyte);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_MATRIX_INDEX_ARRAY_SIZE_OES, &i);
    EXPECT_EQ(i, 3);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_MATRIX_INDEX_ARRAY_TYPE_OES, &i);
    EXPECT_EQ(i, GL_UNSIGNED_BYTE);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_MATRIX_INDEX_ARRAY_STRIDE_OES, &i);
    EXPECT_EQ(i, 3);
    EXPECT_GL_NO_ERROR();
    glGetPointerv(GL_MATRIX_INDEX_ARRAY_POINTER_OES, &ptr);
    EXPECT_EQ(ptr, ubyte);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_MATRIX_INDEX_ARRAY_BUFFER_BINDING_OES, &i);
    EXPECT_EQ(i, 0);
    EXPECT_GL_NO_ERROR();

    glWeightPointerOES(2, GL_FLOAT, 2 * sizeof(GLfloat), flt);
    glGetIntegerv(GL_WEIGHT_ARRAY_SIZE_OES, &i);
    EXPECT_EQ(i, 2);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_WEIGHT_ARRAY_TYPE_OES, &i);
    EXPECT_EQ(i, GL_FLOAT);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_WEIGHT_ARRAY_STRIDE_OES, &i);
    EXPECT_EQ(i, static_cast<GLint>(2 * sizeof(GLfloat)));
    EXPECT_GL_NO_ERROR();
    glGetPointerv(GL_WEIGHT_ARRAY_POINTER_OES, &ptr);
    EXPECT_EQ(ptr, flt);
    EXPECT_GL_NO_ERROR();
    glGetIntegerv(GL_WEIGHT_ARRAY_BUFFER_BINDING_OES, &i);
    EXPECT_EQ(i, 0);
    EXPECT_GL_NO_ERROR();

    GLuint bufs[2] = {};
    glGenBuffers(2, bufs);
    glBindBuffer(GL_ARRAY_BUFFER, bufs[0]);
    glBufferData(GL_ARRAY_BUFFER, 12, ubyte, GL_STATIC_DRAW);
    glMatrixIndexPointerOES(3, GL_UNSIGNED_BYTE, 3, nullptr);
    EXPECT_GL_NO_ERROR();
    glBindBuffer(GL_ARRAY_BUFFER, bufs[1]);
    glBufferData(GL_ARRAY_BUFFER, 12 * sizeof(GLfloat), flt, GL_STATIC_DRAW);
    glWeightPointerOES(2, GL_FLOAT, 2 * sizeof(GLfloat), nullptr);
    EXPECT_GL_NO_ERROR();

    glGetPointerv(GL_MATRIX_INDEX_ARRAY_POINTER_OES, &ptr);
    EXPECT_EQ(ptr, nullptr);
    glGetIntegerv(GL_MATRIX_INDEX_ARRAY_BUFFER_BINDING_OES, &i);
    EXPECT_EQ(static_cast<GLuint>(i), bufs[0]);

    glGetPointerv(GL_WEIGHT_ARRAY_POINTER_OES, &ptr);
    EXPECT_EQ(ptr, nullptr);
    glGetIntegerv(GL_WEIGHT_ARRAY_BUFFER_BINDING_OES, &i);
    EXPECT_EQ(static_cast<GLuint>(i), bufs[1]);

    glDeleteBuffers(2, bufs);
    glDisableClientState(GL_MATRIX_INDEX_ARRAY_OES);
    glDisableClientState(GL_WEIGHT_ARRAY_OES);
    glDisable(GL_MATRIX_PALETTE_OES);
}

TEST_P(OESMatrixPaletteTest, BasicDraw)
{
    ANGLE_SKIP_TEST_IF(!IsGLExtensionEnabled("GL_OES_matrix_palette"));
    float red_vertices[] = {
        -2.0f, -1.0f, 2.0f, -2.0f, 0.0f, 2.0f, -1.0f, 0.0f, 1.0f, -1.0f, -1.0f, 2.0f,
    };
    GLubyte red_indices[] = {0, 0, 0, 0};
    float blue_vertices[] = {
        0.0f, 0.0f, 2.0f, 0.0f, 1.0f, 2.0f, 0.5f, 1.0f, 2.0f, 0.5f, 0.0f, 2.0f,
    };
    GLubyte blue_indices[] = {1, 1, 1, 1};

    GLfloat weights[]{1.0f, 1.0f, 1.0f, 1.0f};
    GLushort elems[] = {0, 1, 2, 0, 2, 3};

    glViewport(0, 0, 128, 128);

    glEnable(GL_MATRIX_PALETTE_OES);
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_MATRIX_INDEX_ARRAY_OES);
    glEnableClientState(GL_WEIGHT_ARRAY_OES);
    glMatrixMode(GL_MATRIX_PALETTE_OES);

    glCurrentPaletteMatrixOES(0);
    glLoadIdentity();
    glTranslatef(1.0, 0.0, -1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glScalef(2.0, 1.0, -0.5);
    glCurrentPaletteMatrixOES(1);
    glLoadPaletteFromModelViewMatrixOES();

    glColor4f(1.0, 0.0, 0.0, 1.0);
    glVertexPointer(3, GL_FLOAT, 3 * sizeof(GLfloat), red_vertices);
    glMatrixIndexPointerOES(1, GL_UNSIGNED_BYTE, sizeof(GLubyte), red_indices);
    glWeightPointerOES(1, GL_FLOAT, sizeof(GLfloat), weights);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, elems);
    EXPECT_GL_NO_ERROR();

    glColor4f(0.0, 0.0, 1.0, 1.0);
    glVertexPointer(3, GL_FLOAT, 3 * sizeof(GLfloat), blue_vertices);
    glMatrixIndexPointerOES(1, GL_UNSIGNED_BYTE, sizeof(GLubyte), blue_indices);
    glWeightPointerOES(1, GL_FLOAT, sizeof(GLfloat), weights);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, elems);
    EXPECT_GL_NO_ERROR();

    GLColor actualColor = ReadColor(0, 0);
    EXPECT_EQ(GLColor(255, 0.0, 0.0, 255), actualColor);
    actualColor = ReadColor(127, 127);
    EXPECT_EQ(GLColor(0.0, 0.0, 255, 255), actualColor);

    glDisable(GL_MATRIX_PALETTE_OES);
    glDisableClientState(GL_MATRIX_INDEX_ARRAY_OES);
    glDisableClientState(GL_WEIGHT_ARRAY_OES);
    glDisableClientState(GL_VERTEX_ARRAY);
    EXPECT_GL_NO_ERROR();
}

// TODO: multi matrix test, normal adjustment test, draws with different mip and weight size

ANGLE_INSTANTIATE_TEST_ES1(OESMatrixPaletteTest);
