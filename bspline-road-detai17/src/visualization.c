/**
 * @file visualization.c
 * @brief Cài đặt trực quan hoá OpenGL/GLUT.
 */
#include "visualization.h"

#include <GL/freeglut.h>
#include <stdlib.h>

/* --- Task 9.1 ------------------------------------------------------------- */

void drawPixels(const Point2D *pts, int count,
                float r, float g, float b, float size) {
    if (!pts || count <= 0) return;
    glPointSize(size);
    glColor3f(r, g, b);
    glBegin(GL_POINTS);
    for (int i = 0; i < count; i++)
        glVertex2d(pts[i].x, pts[i].y);
    glEnd();
}

/* --- Task 9.2 ------------------------------------------------------------- */

void drawControlPolygon(const Point2D *ctrl, int n,
                        float r, float g, float b) {
    if (!ctrl || n <= 0) return;

    /* Đường gấp khúc nối control point. */
    glColor3f(r, g, b);
    glLineWidth(1.0f);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < n; i++)
        glVertex2d(ctrl[i].x, ctrl[i].y);
    glEnd();

    /* Đỉnh control point. */
    glPointSize(6.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < n; i++)
        glVertex2d(ctrl[i].x, ctrl[i].y);
    glEnd();
}

/* --- Task 9.3 ------------------------------------------------------------- */

void drawBSplineCurve(const Point2D *curve, int count,
                      float r, float g, float b, float width) {
    if (!curve || count <= 0) return;
    glColor3f(r, g, b);
    glLineWidth(width);
    glBegin(GL_LINE_STRIP);
    for (int i = 0; i < count; i++)
        glVertex2d(curve[i].x, curve[i].y);
    glEnd();
}

/* --- Vòng lặp hiển thị (dùng biến static cho callback GLUT) --------------- */

static const Point2D *s_pixels;  static int s_npix;
static const Point2D *s_ctrl;    static int s_nctrl;
static const Point2D *s_curve;   static int s_ncurve;

static void display_cb(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    drawPixels(s_pixels, s_npix, 1.0f, 0.0f, 0.0f, 2.0f);          /* đỏ  */
    drawControlPolygon(s_ctrl, s_nctrl, 1.0f, 0.0f, 1.0f);        /* tím */
    drawBSplineCurve(s_curve, s_ncurve, 0.0f, 0.7f, 0.0f, 2.0f);  /* lục */
    glutSwapBuffers();
}

static void key_cb(unsigned char key, int x, int y) {
    (void)x; (void)y;
    if (key == 27) glutLeaveMainLoop(); /* ESC */
}

/* Tính hộp bao của toàn bộ điểm để thiết lập khung nhìn. */
static void compute_bounds(double *minx, double *maxx,
                           double *miny, double *maxy) {
    *minx = *miny = 1e18;
    *maxx = *maxy = -1e18;
    const Point2D *sets[3] = { s_pixels, s_ctrl, s_curve };
    int counts[3] = { s_npix, s_nctrl, s_ncurve };
    for (int s = 0; s < 3; s++) {
        if (!sets[s]) continue;
        for (int i = 0; i < counts[s]; i++) {
            if (sets[s][i].x < *minx) *minx = sets[s][i].x;
            if (sets[s][i].x > *maxx) *maxx = sets[s][i].x;
            if (sets[s][i].y < *miny) *miny = sets[s][i].y;
            if (sets[s][i].y > *maxy) *maxy = sets[s][i].y;
        }
    }
    if (*minx > *maxx) { *minx = 0; *maxx = 1; *miny = 0; *maxy = 1; }
}

void runVisualization(const Point2D *pixels, int npix,
                      const Point2D *ctrl,   int nctrl,
                      const Point2D *curve,  int ncurve,
                      int *argc, char **argv) {
    s_pixels = pixels; s_npix   = npix;
    s_ctrl   = ctrl;   s_nctrl  = nctrl;
    s_curve  = curve;  s_ncurve = ncurve;

    glutInit(argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("B-Spline Road Reconstruction");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); /* nền trắng */

    /* Khung nhìn chính tắc bao dữ liệu, chừa lề 5%. */
    double minx, maxx, miny, maxy;
    compute_bounds(&minx, &maxx, &miny, &maxy);
    double mx = (maxx - minx) * 0.05 + 1e-6;
    double my = (maxy - miny) * 0.05 + 1e-6;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(minx - mx, maxx + mx, miny - my, maxy + my);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(display_cb);
    glutKeyboardFunc(key_cb);
    glutMainLoop();
}
