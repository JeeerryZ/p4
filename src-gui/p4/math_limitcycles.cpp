/*  This file is part of P4
 *
 *  Copyright (C) 1996-2017  J.C. Artés, P. De Maesschalck, F. Dumortier
 *                           C. Herssens, J. Llibre, O. Saleta, J. Torregrosa
 *
 *  P4 is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Lesser General Public License as published
 *  by the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "math_limitcycles.h"

#include "custom.h"
#include "math_charts.h"
#include "math_orbits.h"
#include "math_p4.h"
#include "plot_tools.h"
#include "win_limitcycles.h"

#include <cmath>

// static functions

// Order two points by where they lie along the transverse section.
//
// This used to be earlierOnSection, which compares (x, y) lexicographically --
// x first, and y only when the two x values are exactly equal.  On a vertical
// section every point shares the same x, but a return point is only brought
// onto the section by bisection to within 1e-8, so its x carries a small
// residual of either sign.  The x values are therefore never exactly equal,
// the y comparison is never reached, and the ordering that drives the entire
// search degenerates into noise: on the natural section of a Lienard system,
// the y axis, no limit cycle could ever be found.
//
// Projecting onto the section direction orders the points by the only
// parameter that means anything here, and behaves identically for a section of
// any orientation.

static double s_LCoriginX, s_LCoriginY;   // first endpoint of the section
static double s_LCdirX, s_LCdirY;         // unit vector along it

static double sectionParam(double *p)
{
    double r[2];

    MATHFUNC(sphere_to_R2)(p[0], p[1], p[2], r);
    return (r[0] - s_LCoriginX) * s_LCdirX + (r[1] - s_LCoriginY) * s_LCdirY;
}

static bool earlierOnSection(double *p, double *q)
{
    return sectionParam(p) < sectionParam(q);
}

static double sectionParamR2(double x, double y)
{
    return (x - s_LCoriginX) * s_LCdirX + (y - s_LCoriginY) * s_LCdirY;
}

// The plane-coordinate counterpart.  It replaces a lexicographic (x, y)
// comparison that had exactly the same defect as less2: on a vertical section
// every x is identical, so the ordering fell through to a floating-point
// residual.  The loop that advances along the section compares against a
// returned point, whose x carries a 1e-9 residual, so once the step in x is
// genuinely zero that loop could never terminate at all.
static bool earlierOnSectionR2(double ax, double ay, double bx, double by)
{
    return sectionParamR2(ax, ay) < sectionParamR2(bx, by);
}

static bool eval_orbit(double qp[3], double a, double b, double c, double pp[3],
                       int dir)
{
    double p1[3], p2[3];
    double hhi, h_max, h_min, hhi2, i;
    int dashes, d;
    bool ok;

    ok = false;

    hhi = (double)dir * g_VFResults.config_step_;
    h_max = g_VFResults.config_hma_;
    h_min = g_VFResults.config_hmi_;
    copy_x_into_y(qp, p1);
    MATHFUNC(integrate_sphere_orbit)
    (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
    for (i = 0; i <= g_VFResults.config_lc_numpoints_; i++) {
        copy_x_into_y(p2, p1);
        MATHFUNC(integrate_sphere_orbit)
        (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
        if ((MATHFUNC(eval_lc)(p1, a, b, c) * MATHFUNC(eval_lc)(p2, a, b, c)) <=
            0) {
            // we have crossed the line on which the transverse section is
            // located
            // (a*X+b*Y+c*Z has changed sign)

            ok = true;
            break;
        }
    }

    if (ok) {
        ok = 0;
        copy_x_into_y(p2, p1);
        MATHFUNC(integrate_sphere_orbit)
        (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
        for (i = 0; i <= g_VFResults.config_lc_numpoints_; i++) {
            copy_x_into_y(p2, p1);
            hhi2 = hhi;
            MATHFUNC(integrate_sphere_orbit)
            (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
            if ((MATHFUNC(eval_lc)(p1, a, b, c) *
                 MATHFUNC(eval_lc)(p2, a, b, c)) <= 0) {
                ok = 1;
                break;
            }
        }
        if (ok) {
            if (fabs(hhi2) < fabs(hhi))
                hhi = hhi2;

            /* find the intersection point p3 with the poincare section
                with a precision of 1e-8         */

            if ((fabs(MATHFUNC(eval_lc)(p2, a, b, c)) <= 1e-8) ||
                fabs(hhi2) <= h_min) {
                copy_x_into_y(p2, pp);
            } else {
                while (1) {
                    hhi2 = hhi / 2.0;
                    MATHFUNC(integrate_sphere_orbit)
                    (p1[0], p1[1], p1[2], pp, &hhi2, &dashes, &d, h_min,
                     fabs(hhi2));
                    if ((fabs(MATHFUNC(eval_lc)(pp, a, b, c)) <= 1e-8) ||
                        (fabs(hhi2) <= h_min))
                        break;
                    if ((MATHFUNC(eval_lc)(p1, a, b, c) *
                         MATHFUNC(eval_lc)(pp, a, b, c)) > 0) {
                        copy_x_into_y(pp, p1);
                        hhi = (double)dir * (fabs(hhi) - fabs(hhi2));
                    } else
                        hhi = hhi2;
                }
            }
        }
    }
    return ok;
}

// function definitions

void searchLimitCycle(QWinSphere *spherewnd, double x0, double y0, double x1,
                      double y1, double grid)
{
    double z, p1[3], pf1[3], pb1[3], rf1[2], rb1[2];
    double p2[3], pf2[3], pb2[3], rf2[2], rb2[2], p3[3];
    double a, b, c, h1, h2, x, y;
    int okf1, okb1, okf2, okb2, found;
    int t = 0;

    if (x1 < x0) {
        z = x0;
        x0 = x1;
        x1 = z;
        z = y0;
        y0 = y1;
        y1 = z;
    } else if ((x0 == x1) && (y1 < y0)) {
        z = y0;
        y0 = y1;
        y1 = z;
    }

    // The step along the section is taken straight from the endpoints rather
    // than from cos/sin of the angle.  cos(atan2(dy, 0)) is 6.1e-17, not 0, so
    // a vertical section picked up a phantom step in x -- and the scan below
    // ends on a lexicographic (x, y) comparison that looks at x first.  On a
    // section lying on the y axis that phantom step pushed x0 past x1 on the
    // very first iteration, so the search gave up after a single point without
    // reporting anything.  It bit any vertical section with |x| smaller than
    // about the grid size, which is exactly where the natural section of a
    // Lienard system sits.
    double dx{x1 - x0};
    double dy{y1 - y0};
    double seclen{std::sqrt(dx * dx + dy * dy)};

    if (seclen == 0.0)
        return; // degenerate section: the two endpoints coincide

    z = atan2(dy, dx);
    h1 = grid * dx / seclen;
    h2 = grid * dy / seclen;

    // Reference frame for earlierOnSection(); x0/y0 still hold the first
    // endpoint here, the scan below advances them.
    s_LCoriginX = x0;
    s_LCoriginY = y0;
    s_LCdirX = dx / seclen;
    s_LCdirY = dy / seclen;
    if ((z <= PI_DIV4) && (z >= -PI_DIV4)) {
        a = (y1 - y0) / (x1 - x0);
        b = -1.0;
        c = y0 - a * x0;
    } else {
        a = -1.0;
        b = (x1 - x0) / (y1 - y0);
        c = x0 - b * y0;
    }

    // transverse section is located on the line a*X+b*Y+c*Z=0
    okf1 = 0;
    okb1 = 0;

    MATHFUNC(R2_to_sphere)(x1, y1, p2);

    found = 1;
    while (found) {
        found = 0; // assume not found
        while (1) {
            if (++t == g_VFResults.config_lc_value_) {
                t = 0;
                if (stop_search_limit()) {
                    okf1 = 0;
                    okb1 = 0;
                    break;
                }
            }

            MATHFUNC(R2_to_sphere)(x0, y0, p1);
            if (okf1)
                okf1 = 0;
            else {
                okf1 = eval_orbit(p1, a, b, c, pf1, 1);
                if (okf1 && earlierOnSection(p1, pf1) &&
                    earlierOnSection(pf1, p2))
                    break;
            }
            if (okb1)
                okb1 = 0;
            else {
                okb1 = eval_orbit(p1, a, b, c, pb1, -1);
                if (okb1 && earlierOnSection(p1, pb1) &&
                    earlierOnSection(pb1, p2))
                    break;
            }
            if (okf1 && okb1 && earlierOnSection(pf1, p1) &&
                earlierOnSection(p2, pb1)) {
                okf1 = 0;
                okb1 = 0;
                break;
            }
            if (okf1 && okb1 && earlierOnSection(p2, pf1) &&
                earlierOnSection(pb1, p1)) {
                okf1 = 0;
                okb1 = 0;
                break;
            }

            x0 += h1;
            y0 += h2;

            if (earlierOnSectionR2(x1, y1, x0, y0)) {
                okf1 = 0;
                okb1 = 0;
                break;
            }
            write_to_limit_window(x0, y0);
        }
        if (okf1 || okb1) {
            while (1) {
                x = x0;
                y = y0;
                //              write_to_limit_window(x0,y0);
                if (++t == g_VFResults.config_lc_value_) {
                    t = 0;
                    if (stop_search_limit()) {
                        okf1 = 0;
                        okb1 = 0;
                        break;
                    }
                }

                if (okf1) {
                    MATHFUNC(sphere_to_R2)(pf1[0], pf1[1], pf1[2], rf1);
                    while (1) {
                        x = x + h1;
                        y = y + h2;
                        if (earlierOnSectionR2(rf1[0], rf1[1], x, y))
                            break;
                    }
                    if (earlierOnSectionR2(x1, y1, x, y))
                        break;
                    MATHFUNC(R2_to_sphere)(x, y, p3);
                    okf2 = eval_orbit(p3, a, b, c, pf2, 1);
                    if (okf2) {
                        if (earlierOnSection(pf2, p3) &&
                            earlierOnSection(p1, pf2)) {
                            MATHFUNC(sphere_to_R2)(pf2[0], pf2[1], pf2[2], rf2);
                            spherewnd->prepareDrawing();
                            drawLimitCycle(spherewnd, (rf1[0] + rf2[0]) / 2,
                                           (rf1[1] + rf2[1]) / 2, a, b, c);
                            spherewnd->finishDrawing();
                            found = 1;
                            p1[0] = p3[0];
                            p1[1] = p3[1];
                            p1[2] = p3[2];
                            x0 = x;
                            y0 = y;
                            break;
                        }
                        if (earlierOnSection(pf2, p2)) {
                            p1[0] = p3[0];
                            p1[1] = p3[1];
                            p1[2] = p3[2];
                            pf1[0] = pf2[0];
                            pf1[1] = pf2[1];
                            pf1[2] = pf2[2];
                            x0 = x;
                            y0 = y;
                        }
                    } else {
                        found = 1;
                        x0 = x;
                        y0 = y;
                        break;
                    }
                } else {
                    MATHFUNC(sphere_to_R2)(pb1[0], pb1[1], pb1[2], rb1);
                    while (1) {
                        x = x + h1;
                        y = y + h2;
                        if (earlierOnSectionR2(rb1[0], rb1[1], x, y))
                            break;
                    }
                    if (earlierOnSectionR2(x1, y1, x, y))
                        break;
                    MATHFUNC(R2_to_sphere)(x, y, p3);
                    okb2 = eval_orbit(p3, a, b, c, pb2, -1);
                    if (okb2) {
                        if (earlierOnSection(pb2, p3) &&
                            earlierOnSection(p1, pb2)) {
                            MATHFUNC(sphere_to_R2)(pb2[0], pb2[1], pb2[2], rb2);
                            spherewnd->prepareDrawing();
                            drawLimitCycle(spherewnd, (rb1[0] + rb2[0]) / 2,
                                           (rb1[1] + rb2[1]) / 2, a, b, c);
                            spherewnd->finishDrawing();
                            found = 1;
                            p1[0] = p3[0];
                            p1[1] = p3[1];
                            p1[2] = p3[2];
                            x0 = x;
                            y0 = y;
                            break;
                        }
                        if (earlierOnSection(pb2, p2)) {
                            p1[0] = p3[0];
                            p1[1] = p3[1];
                            p1[2] = p3[2];
                            pb1[0] = pb2[0];
                            pb1[1] = pb2[1];
                            pb1[2] = pb2[2];
                            x0 = x;
                            y0 = y;
                        }
                    } else {
                        found = 1;
                        x0 = x;
                        y0 = y;
                        break;
                    }
                }
            }
        }
    }
}

void drawLimitCycle(QWinSphere *spherewnd, double x, double y, double a,
                    double b, double c)
{
    double p1[3], p2[3];
    double hhi, h_max, h_min;
    int dashes, d;

    if (g_VFResults.current_lim_cycle_ == nullptr) {
        g_VFResults.first_lim_cycle_ = new orbits;
        g_VFResults.current_lim_cycle_ = g_VFResults.first_lim_cycle_;
    } else {
        g_VFResults.current_lim_cycle_->next_orbit = new orbits;
        g_VFResults.current_lim_cycle_ =
            g_VFResults.current_lim_cycle_->next_orbit;
    }

    MATHFUNC(R2_to_sphere)(x, y, p1);
    copy_x_into_y(p1, g_VFResults.current_lim_cycle_->pcoord);
    g_VFResults.current_lim_cycle_->color = CLIMIT;
    g_VFResults.current_lim_cycle_->f_orbits = nullptr;
    g_VFResults.current_lim_cycle_->next_orbit = nullptr;
    hhi = g_VFResults.config_step_;
    h_max = g_VFResults.config_hma_;
    h_min = g_VFResults.config_hmi_;
    (*plot_p)(spherewnd, p1, CLIMIT);
    MATHFUNC(integrate_sphere_orbit)
    (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
    g_VFResults.current_lim_cycle_->f_orbits = new orbits_points;
    g_VFResults.current_lim_cycle_->current_f_orbits =
        g_VFResults.current_lim_cycle_->f_orbits;
    copy_x_into_y(p2, g_VFResults.current_lim_cycle_->current_f_orbits->pcoord);
    g_VFResults.current_lim_cycle_->current_f_orbits->color = CLIMIT;
    g_VFResults.current_lim_cycle_->current_f_orbits->dashes =
        g_VFResults.config_dashes_;
    g_VFResults.current_lim_cycle_->current_f_orbits->next_point = nullptr;
    if (g_VFResults.config_dashes_)
        (*plot_l)(spherewnd, p1, p2, CLIMIT);
    else
        (*plot_p)(spherewnd, p2, CLIMIT);
    while (1) {
        copy_x_into_y(p2, p1);
        MATHFUNC(integrate_sphere_orbit)
        (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
        g_VFResults.current_lim_cycle_->current_f_orbits->next_point =
            new orbits_points;
        g_VFResults.current_lim_cycle_->current_f_orbits =
            g_VFResults.current_lim_cycle_->current_f_orbits->next_point;
        copy_x_into_y(p2,
                      g_VFResults.current_lim_cycle_->current_f_orbits->pcoord);
        g_VFResults.current_lim_cycle_->current_f_orbits->color = CLIMIT;
        g_VFResults.current_lim_cycle_->current_f_orbits->dashes =
            g_VFResults.config_dashes_;
        g_VFResults.current_lim_cycle_->current_f_orbits->next_point = nullptr;
        if (g_VFResults.config_dashes_)
            (*plot_l)(spherewnd, p1, p2, CLIMIT);
        else
            (*plot_p)(spherewnd, p2, CLIMIT);

        if ((MATHFUNC(eval_lc)(p1, a, b, c) * MATHFUNC(eval_lc)(p2, a, b, c)) <=
            0)
            break;
    }
    copy_x_into_y(p2, p1);
    MATHFUNC(integrate_sphere_orbit)
    (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
    while (1) {
        copy_x_into_y(p2, p1);
        MATHFUNC(integrate_sphere_orbit)
        (p1[0], p1[1], p1[2], p2, &hhi, &dashes, &d, h_min, h_max);
        g_VFResults.current_lim_cycle_->current_f_orbits->next_point =
            new orbits_points;
        g_VFResults.current_lim_cycle_->current_f_orbits =
            g_VFResults.current_lim_cycle_->current_f_orbits->next_point;
        copy_x_into_y(p2,
                      g_VFResults.current_lim_cycle_->current_f_orbits->pcoord);
        g_VFResults.current_lim_cycle_->current_f_orbits->color = CLIMIT;
        g_VFResults.current_lim_cycle_->current_f_orbits->dashes =
            g_VFResults.config_dashes_;
        g_VFResults.current_lim_cycle_->current_f_orbits->next_point = nullptr;
        if ((MATHFUNC(eval_lc)(p1, a, b, c) * MATHFUNC(eval_lc)(p2, a, b, c)) <=
            0)
            break;
        if (g_VFResults.config_dashes_)
            (*plot_l)(spherewnd, p1, p2, CLIMIT);
        else
            (*plot_p)(spherewnd, p2, CLIMIT);
    }
    MATHFUNC(R2_to_sphere)(x, y, p2);
    copy_x_into_y(p2, g_VFResults.current_lim_cycle_->current_f_orbits->pcoord);
    if (g_VFResults.config_dashes_)
        (*plot_l)(spherewnd, p1, p2, CLIMIT);
    else
        (*plot_p)(spherewnd, p2, CLIMIT);
}

void drawLimitCycles(QWinSphere *spherewnd)
{
    struct orbits *orbit;

    orbit = g_VFResults.first_lim_cycle_;

    if (orbit != nullptr) {
        do {
            drawOrbit(spherewnd, orbit->pcoord, orbit->f_orbits, orbit->color);
        } while ((orbit = orbit->next_orbit) != nullptr);
    }
}

// -----------------------------------------------------------------------
//                      DELETELASTLIMITCYCLE
// -----------------------------------------------------------------------

void deleteLastLimitCycle(QWinSphere *spherewnd)
{
    struct orbits *orbit1, *orbit2;

    if (g_VFResults.current_lim_cycle_ == nullptr)
        return;

    orbit2 = g_VFResults.current_lim_cycle_;
    drawOrbit(spherewnd, orbit2->pcoord, orbit2->f_orbits,
              spherewnd->spherebgcolor_);

    if (g_VFResults.first_lim_cycle_ == g_VFResults.current_lim_cycle_) {
        g_VFResults.first_lim_cycle_ = nullptr;
        g_VFResults.current_lim_cycle_ = nullptr;
    } else {
        orbit1 = g_VFResults.first_lim_cycle_;

        do {
            g_VFResults.current_lim_cycle_ = orbit1;
            orbit1 = orbit1->next_orbit;
        } while (orbit1 != orbit2);

        g_VFResults.current_lim_cycle_->next_orbit = nullptr;
    }
    g_VFResults.deleteOrbitPoint(orbit2->f_orbits);
    delete orbit2; // free( orbit2 );
    orbit2 = nullptr;
}
