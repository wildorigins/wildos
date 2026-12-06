#version 440

// Hive: the Cooler face's honeycomb across the whole screen. Hexagons with
// a point at the top, a sixth of the screen's height apart in rows of
// alternating offset, each tinted by its bearing from the centre, with a
// band of light running out from the middle and the colours turning
// slowly. None in a circle round the middle, where the temperatures go, and
// those at its rim fade in.

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec2 size;
    float time;
    // Negative for the rainbow; otherwise the theme colour's hue in degrees.
    float hue;
    float saturation;
};

const vec3 ground = vec3(5.0, 6.0, 10.0) / 255.0;

vec3 hsl(float h, float s, float l)
{
    vec3 k = mod(vec3(0.0, 8.0, 4.0) + h / 30.0, 12.0);
    float a = s * min(l, 1.0 - l);
    return l - a * clamp(min(k - 3.0, 9.0 - k), -1.0, 1.0);
}

void main()
{
    vec2 p = qt_TexCoord0 * size;
    float H = size.y;
    float R = H / 15.0;
    vec2 step = vec2(R * sqrt(3.0), R * 1.5);
    vec2 centre = 0.5 * size;

    // The nearest centre: the row above or below, each with its own offset.
    float row = floor(p.y / step.y);
    vec2 best = vec2(0.0);
    float bestDist = 1e9;
    for (int i = 0; i < 2; ++i) {
        float r = row + float(i);
        float shift = mod(r, 2.0) > 0.5 ? 0.5 * step.x : 0.0;
        float q = floor((p.x - shift) / step.x + 0.5);
        vec2 c = vec2(q * step.x + shift, r * step.y);
        float d = dot(p - c, p - c);
        if (d < bestDist) {
            bestDist = d;
            best = c;
        }
    }

    vec3 colour = ground;
    float reach = length(best - centre);
    float hole = 0.2 * H;
    if (reach >= hole) {
        // Point at the top: flat sides left and right.
        float c = R - 2.5;
        vec2 q = abs(p - best);
        float apothem = c * 0.8660254;
        float edge = max(q.x, 0.5 * q.x + 0.8660254 * q.y) - apothem;
        float soft = max(fwidth(edge), 1e-3);
        float inside = 1.0 - smoothstep(-0.5 * soft, 0.5 * soft, edge);

        float bearing = degrees(atan(best.y - centre.y, best.x - centre.x));
        float h = hue < 0.0 ? mod(bearing + time * 22.0 + 360.0, 360.0) : mod(hue + 14.0 * sin(radians(bearing) + time * 0.4) + 360.0, 360.0);
        float l = (30.0 + 20.0 * sin(reach / H * 11.0 - time * 2.1)) / 100.0;
        float fade = clamp((reach - hole) / (H * 0.08), 0.0, 1.0);
        float a = (0.25 + 0.75 * fade) * inside;
        colour = mix(colour, hsl(h, hue < 0.0 ? 0.88 : saturation, l), a);
    }
    fragColor = vec4(colour, 1.0) * qt_Opacity;
}
