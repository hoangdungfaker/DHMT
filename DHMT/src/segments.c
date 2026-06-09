/**
 * @file segments.c
 * @brief Cài đặt làm mảnh Zhang-Suen và tách đoạn đường từ bộ xương.
 */
#include "segments.h"
#include <stdlib.h>
#include <math.h>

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

void pruneSkeleton(Image *skel, int max_spur_len) {
    if (!skel || max_spur_len <= 0) return;
    int w = skel->width, h = skel->height;
    int n = w * h;
    unsigned char *d = skel->data;

    for (int step = 0; step < max_spur_len; step++) {
        int *to_remove = (int *)calloc((size_t)n, sizeof(int));
        if (!to_remove) return;

        int any_removed = 0;
        for (int p = 0; p < n; p++) {
            if (d[p] != 0) continue;

            int deg = degree(d, w, h, p);
            if (deg == 1) {
                int len = 0;
                int cur = p;
                int path[64];
                path[len++] = cur;

                int is_spur = 0;
                while (len <= max_spur_len) {
                    int next_px = -1;
                    int cx = cur % w, cy = cur / w;
                    for (int k = 0; k < 8; k++) {
                        int nx = cx + DX[k], ny = cy + DY[k];
                        if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;
                        int np2 = ny * w + nx;
                        if (d[np2] == 0) {
                            int is_back = 0;
                            for (int j = 0; j < len; j++) {
                                if (path[j] == np2) { is_back = 1; break; }
                            }
                            if (!is_back) {
                                next_px = np2;
                                break;
                            }
                        }
                    }

                    if (next_px == -1) {
                        is_spur = 1;
                        break;
                    }

                    int cur_deg = degree(d, w, h, cur);
                    if (cur_deg >= 3) {
                        is_spur = 1;
                        len--;
                        break;
                    }

                    path[len++] = next_px;
                    cur = next_px;
                }

                if (is_spur) {
                    for (int i = 0; i < len; i++) {
                        to_remove[path[i]] = 1;
                    }
                }
            }
        }

        for (int p = 0; p < n; p++) {
            if (to_remove[p]) {
                d[p] = 255;
                any_removed = 1;
            }
        }
        free(to_remove);
        if (!any_removed) break;
    }
}

void cleanSkeleton(Image *skel) {
    if (!skel || !skel->data || skel->channels != 1) return;
    int w = skel->width, h = skel->height;
    unsigned char *d = skel->data;

    int changed = 1;
    for (int pass = 0; pass < 10 && changed; pass++) {
        changed = 0;
        unsigned char *to_remove = (unsigned char *)calloc((size_t)w * h, 1);
        if (!to_remove) return;

        for (int y = 1; y < h - 1; y++) {
            for (int x = 1; x < w - 1; x++) {
                int p = y * w + x;
                if (d[p] != 0 || to_remove[p]) continue;

                int neighbors[8];
                int n_count = 0;
                for (int k = 0; k < 8; k++) {
                    int nx = x + DX[k], ny = y + DY[k];
                    int np2 = ny * w + nx;
                    if (d[np2] == 0 && !to_remove[np2]) {
                        neighbors[n_count++] = np2;
                    }
                }

                int found = 0;
                for (int i = 0; i < n_count && !found; i++) {
                    int n1 = neighbors[i];
                    int n1x = n1 % w, n1y = n1 / w;
                    for (int j = i + 1; j < n_count && !found; j++) {
                        int n2 = neighbors[j];
                        int n2x = n2 % w, n2y = n2 / w;

                        int ddx = abs(n1x - n2x);
                        int ddy = abs(n1y - n2y);
                        if (ddx <= 1 && ddy <= 1) {
                            int deg_p  = degree(d, w, h, p);
                            int deg_n1 = degree(d, w, h, n1);
                            int deg_n2 = degree(d, w, h, n2);

                            int remove_target = p;
                            int min_deg = deg_p;
                            if (deg_n1 < min_deg) {
                                min_deg = deg_n1;
                                remove_target = n1;
                            }
                            if (deg_n2 < min_deg) {
                                remove_target = n2;
                            }

                            to_remove[remove_target] = 1;
                            changed = 1;
                            found = 1;
                        }
                    }
                }
            }
        }

        for (int i = 0; i < w * h; i++) {
            if (to_remove[i]) {
                d[i] = 255;
            }
        }
        free(to_remove);
    }
}
