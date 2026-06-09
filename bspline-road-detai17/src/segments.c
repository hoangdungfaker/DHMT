/**
 * @file segments.c
 * @brief Cài đặt làm mảnh Zhang-Suen và tách đoạn đường từ bộ xương.
 */
#include "segments.h"
#include <stdlib.h>

/* foreground = đường = giá trị 0. Trả 1 nếu (x,y) thuộc đường. */
static int fg(const unsigned char *d, int w, int h, int x, int y) {
    if (x < 0 || y < 0 || x >= w || y >= h) return 0;
    return d[y * w + x] == 0 ? 1 : 0;
}

/* --- Làm mảnh Zhang-Suen -------------------------------------------------- */

int thinZhangSuen(Image *binary) {
    if (!binary || !binary->data || binary->channels != 1) return 1;
    const int w = binary->width, h = binary->height;
    unsigned char *d = binary->data;

    unsigned char *del = (unsigned char *)calloc((size_t)w * h, 1);
    if (!del) return 2;

    int changed = 1;
    while (changed) {
        changed = 0;
        for (int step = 0; step < 2; step++) {
            int n_del = 0;
            for (int y = 1; y < h - 1; y++) {
                for (int x = 1; x < w - 1; x++) {
                    if (!fg(d, w, h, x, y)) continue;
                    int p2 = fg(d, w, h, x,   y-1);
                    int p3 = fg(d, w, h, x+1, y-1);
                    int p4 = fg(d, w, h, x+1, y);
                    int p5 = fg(d, w, h, x+1, y+1);
                    int p6 = fg(d, w, h, x,   y+1);
                    int p7 = fg(d, w, h, x-1, y+1);
                    int p8 = fg(d, w, h, x-1, y);
                    int p9 = fg(d, w, h, x-1, y-1);
                    int B = p2+p3+p4+p5+p6+p7+p8+p9;
                    if (B < 2 || B > 6) continue;
                    int seq[9] = {p2,p3,p4,p5,p6,p7,p8,p9,p2};
                    int A = 0;
                    for (int k = 0; k < 8; k++)
                        if (seq[k] == 0 && seq[k+1] == 1) A++;
                    if (A != 1) continue;
                    if (step == 0) {
                        if (p2*p4*p6 != 0) continue;
                        if (p4*p6*p8 != 0) continue;
                    } else {
                        if (p2*p4*p8 != 0) continue;
                        if (p2*p6*p8 != 0) continue;
                    }
                    del[y * w + x] = 1;
                    n_del++;
                }
            }
            if (n_del) {
                changed = 1;
                for (int i = 0; i < w * h; i++)
                    if (del[i]) { d[i] = 255; del[i] = 0; }
            }
        }
    }
    free(del);
    return 0;
}

/* --- Tách đoạn ------------------------------------------------------------ */

static const int DX[8] = {-1, 0, 1,-1, 1,-1, 0, 1};
static const int DY[8] = {-1,-1,-1, 0, 0, 1, 1, 1};

/* số láng giềng 8 thuộc đường. */
static int degree(const unsigned char *d, int w, int h, int p) {
    int x = p % w, y = p / w, c = 0;
    for (int k = 0; k < 8; k++)
        if (fg(d, w, h, x + DX[k], y + DY[k])) c++;
    return c;
}

/* thêm một đoạn (mảng chỉ số pixel) vào tập, nếu đủ dài. */
static int push_seg(SegmentSet *S, const int *path, int len, int w, int min_len) {
    if (len < min_len) return 0;
    Segment *grown = (Segment *)realloc(S->segs, sizeof(Segment) * (S->count + 1));
    if (!grown) return -1;
    S->segs = grown;
    Point2D *pts = (Point2D *)malloc(sizeof(Point2D) * len);
    if (!pts) return -1;
    for (int i = 0; i < len; i++) {
        pts[i].x = path[i] % w;
        pts[i].y = path[i] / w;
    }
    S->segs[S->count].pts = pts;
    S->segs[S->count].count = len;
    S->count++;
    return 0;
}

SegmentSet *extractSegments(const Image *skel, int min_len) {
    if (!skel || !skel->data || skel->channels != 1 || min_len < 2) return NULL;
    const int w = skel->width, h = skel->height, n = w * h;
    const unsigned char *d = skel->data;

    SegmentSet *S = (SegmentSet *)calloc(1, sizeof(SegmentSet));
    int *path = (int *)malloc(sizeof(int) * n);
    /* visited edge ở dạng cờ pixel "đã đi qua như pixel-trong-đoạn". */
    unsigned char *inseg = (unsigned char *)calloc((size_t)n, 1);
    /* tránh đi lại cùng một cạnh bắt đầu (nút, láng giềng). */
    unsigned char *startedge = (unsigned char *)calloc((size_t)n * 8, 1);
    if (!S || !path || !inseg || !startedge) {
        free(S); free(path); free(inseg); free(startedge); return NULL;
    }

    /* 1) Đoạn bắt đầu từ nút (đầu mút hoặc ngã). */
    for (int p = 0; p < n; p++) {
        if (d[p] != 0 || degree(d, w, h, p) == 2) continue;
        int px = p % w, py = p / w;
        for (int k = 0; k < 8; k++) {
            int nx = px + DX[k], ny = py + DY[k];
            if (!fg(d, w, h, nx, ny)) continue;
            int nb = ny * w + nx;
            if (startedge[p * 8 + k]) continue;

            int len = 0;
            path[len++] = p;
            int prev = p, cur = nb;
            while (1) {
                path[len++] = cur;
                inseg[cur] = 1;
                if (degree(d, w, h, cur) != 2) break;
                int cx = cur % w, cy = cur / w, next = -1;
                for (int j = 0; j < 8; j++) {
                    int mx = cx + DX[j], my = cy + DY[j];
                    if (!fg(d, w, h, mx, my)) continue;
                    int mp = my * w + mx;
                    if (mp != prev) { next = mp; break; }
                }
                if (next < 0) break;
                prev = cur; cur = next;
            }
            startedge[p * 8 + k] = 1;
            /* chặn truy vết ngược từ đầu kia. */
            int ex = cur % w, ey = cur / w;
            for (int j = 0; j < 8; j++)
                if (ex + DX[j] == prev % w && ey + DY[j] == prev / w)
                    startedge[cur * 8 + j] = 1;
            if (push_seg(S, path, len, w, min_len) < 0) goto fail;
        }
    }

    /* 2) Vòng kín bậc-2 còn sót (không có nút). */
    for (int p = 0; p < n; p++) {
        if (d[p] != 0 || inseg[p] || degree(d, w, h, p) != 2) continue;
        int len = 0, prev = -1, cur = p;
        do {
            path[len++] = cur;
            inseg[cur] = 1;
            int cx = cur % w, cy = cur / w, next = -1;
            for (int j = 0; j < 8; j++) {
                int mx = cx + DX[j], my = cy + DY[j];
                if (!fg(d, w, h, mx, my)) continue;
                int mp = my * w + mx;
                if (mp != prev && !inseg[mp]) { next = mp; break; }
            }
            if (next < 0) break;
            prev = cur; cur = next;
        } while (cur != p && len < n);
        if (push_seg(S, path, len, w, min_len) < 0) goto fail;
    }

    free(path); free(inseg); free(startedge);
    return S;

fail:
    free(path); free(inseg); free(startedge);
    freeSegments(S);
    return NULL;
}

void freeSegments(SegmentSet *s) {
    if (!s) return;
    for (int i = 0; i < s->count; i++) free(s->segs[i].pts);
    free(s->segs);
    free(s);
}
