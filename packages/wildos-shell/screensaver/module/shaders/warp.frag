#version 440

// Warp: beams of light flying out from a dark centre, as the Overclock
// theme's Warp wallpaper draws them, with faint dust drifting out behind.
//
// The board throws 600 beams and 800 grains of dust at random. Testing every
// pixel against all of them is far too slow, so each beam is given its own
// slice of the circle and the dice are thrown per slice from the slice's
// number: a pixel only looks at the beams in its own slice and the ones
// either side. Three sets as on the board: 430 fine beams, 130 wider ones
// with a glow, and 40 broad ones with a bright core. The look is the same;
// only where each beam falls differs.

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec2 size;
    float time;
    // Negative for the rainbow; otherwise the theme colour's hue in degrees.
    float hue;
};

const float TAU = 6.2831853;

uint pcg(uint v)
{
    uint state = v * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

// Six random numbers for one slice of one set.
float dice(uint slice, uint set, uint n)
{
    return float(pcg(slice * 16u + set * 4096u * 16u + n + 1u)) / 4294967295.0;
}

vec3 hsl(float h, float s, float l)
{
    vec3 k = mod(vec3(0.0, 8.0, 4.0) + h / 30.0, 12.0);
    float a = s * min(l, 1.0 - l);
    return l - a * clamp(min(k - 3.0, 9.0 - k), -1.0, 1.0);
}

float tint(float bearing)
{
    return hue < 0.0 ? mod(degrees(bearing) + 250.0, 360.0) : mod(hue + 18.0 * sin(bearing * 2.0), 360.0);
}

// How much of a round-ended stroke of this width from a to b covers the
// pixel at distance along/across it.
float capsule(float along, float across, float a, float b, float width)
{
    float t = clamp(along, a, b);
    float d = length(vec2(along - t, across));
    return clamp(0.5 * width - d + 0.5, 0.0, 1.0) * min(width, 1.0);
}

// One set: slices of the circle, each with one beam.
vec3 beams(vec2 rel, float S, uint set, float slices, int reachSlices)
{
    float r = length(rel);
    float bearing = atan(rel.y, rel.x);
    float own = floor(mod(bearing, TAU) / TAU * slices);
    vec3 light = vec3(0.0);
    for (int k = -reachSlices; k <= reachSlices; ++k) {
        float slice = mod(own + float(k), slices);
        uint id = uint(slice);
        float a = (slice + dice(id, set, 0u)) / slices * TAU;
        float d, l, w, al, T;
        if (set == 0u) {
            d = 220.0 + pow(dice(id, set, 1u), 1.4) * 1300.0;
            l = 40.0 + dice(id, set, 2u) * 260.0 * (d / 900.0);
            w = 0.8 + dice(id, set, 3u) * 1.6;
            al = 0.55;
            T = 6.0 + dice(id, set, 4u) * 6.0;
        } else if (set == 1u) {
            d = 300.0 + dice(id, set, 1u) * 900.0;
            l = 200.0 + dice(id, set, 2u) * 700.0;
            w = 3.0 + dice(id, set, 3u) * 5.0;
            al = 0.85;
            T = 7.0 + dice(id, set, 4u) * 6.0;
        } else {
            d = 420.0 + dice(id, set, 1u) * 700.0;
            l = 500.0 + dice(id, set, 2u) * 1200.0;
            w = 9.0 + dice(id, set, 3u) * 12.0;
            al = 1.0;
            T = 9.0 + dice(id, set, 4u) * 7.0;
        }
        float f = fract(time / T + dice(id, set, 5u));
        float grow = 0.45 + 1.25 * f;
        float op = al * min(1.0, min(f / 0.15, (1.0 - f) / 0.3));
        float d0 = d * grow * S;
        float d1 = (d + l) * grow * S;
        float width = max(0.6, w * S * (0.7 + 0.5 * f));
        // The pixel in the beam's own terms.
        vec2 dir = vec2(cos(a), sin(a));
        float along = dot(rel, dir);
        float across = abs(rel.x * dir.y - rel.y * dir.x);
        if (along < 0.0 || across > 2.0 * width + 2.0) {
            continue;
        }
        float h = tint(a);
        if (w >= 3.0) {
            float g = capsule(along, across, d0 + (d1 - d0) * 0.3, d1, width * 3.4);
            light += hsl(h, 1.0, 0.58) * op * 0.16 * g;
        }
        float cover = capsule(along, across, d0, d1, width);
        if (cover > 0.0) {
            // The board's gradient along the beam: from nothing at the tail
            // to 0.8 at 45% and full at the head, lighter towards the head.
            float s = clamp((along - d0) / max(d1 - d0, 1e-3), 0.0, 1.0);
            float alpha = s < 0.45 ? mix(0.0, 0.8 * op, s / 0.45) : mix(0.8 * op, op, (s - 0.45) / 0.55);
            float lightness = s < 0.45 ? mix(0.58, 0.60, s / 0.45) : mix(0.60, 0.72, (s - 0.45) / 0.55);
            light += hsl(h, 1.0, lightness) * alpha * cover;
        }
        if (w > 5.0) {
            float core = capsule(along, across, d0 + (d1 - d0) * 0.3, d1, width * 0.28);
            light += hsl(h, 1.0, 0.92) * op * 0.9 * core;
        }
    }
    return light;
}

vec3 dust(vec2 rel, float S)
{
    const float slices = 800.0;
    float bearing = atan(rel.y, rel.x);
    float slice = floor(mod(bearing, TAU) / TAU * slices);
    uint id = uint(slice);
    float a = (slice + dice(id, 3u, 0u)) / slices * TAU;
    float d = pow(dice(id, 3u, 1u), 0.7) * 1900.0;
    float al = 0.1 + dice(id, 3u, 2u) * 0.25;
    float T = 26.0 + dice(id, 3u, 3u) * 30.0;
    float f = fract(time / T + dice(id, 3u, 4u));
    vec2 at = vec2(cos(a), sin(a)) * d * (0.6 + 0.9 * f) * S;
    float side = max(1.0, 2.0 * S);
    vec2 q = rel - at;
    if (q.x < 0.0 || q.y < 0.0 || q.x >= side || q.y >= side) {
        return vec3(0.0);
    }
    float h = hue < 0.0 ? mod(degrees(a) + 200.0, 360.0) : hue;
    return hsl(h, 0.9, 0.7) * al * min(1.0, min(f / 0.2, (1.0 - f) / 0.2));
}

void main()
{
    vec2 p = qt_TexCoord0 * size;
    vec2 centre = 0.5 * size;
    vec2 rel = p - centre;
    float S = max(size.x / 2880.0, size.y / 1620.0);

    vec3 c = vec3(2.0, 2.0, 5.0) / 255.0;
    c += dust(rel, S);
    c += beams(rel, S, 0u, 430.0, 1);
    c += beams(rel, S, 1u, 130.0, 1);
    c += beams(rel, S, 2u, 40.0, 2);
    c = min(c, vec3(1.0));

    // The dark centre the beams come out of.
    float r = length(rel) / (520.0 * S);
    float shade = r < 0.55 ? mix(0.92, 0.6, r / 0.55) : mix(0.6, 0.0, clamp((r - 0.55) / 0.45, 0.0, 1.0));
    c *= 1.0 - shade;

    fragColor = vec4(c, 1.0) * qt_Opacity;
}
