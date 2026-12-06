#version 440

// Aurora and Mist: six soft discs of colour drifting over a ground. Each is
// a radial gradient from its colour at some strength in the middle to
// nothing at its edge. Aurora adds them together over a dark ground, as
// light does; Mist lays each over the last on a pale one. Worked out per
// pixel in one pass: six gradients cost less than six full-screen layers.

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec2 size;
    vec4 ground;
    // 1 to add the discs together (Aurora), 0 to lay each over the last.
    float additive;
    // Each disc's centre and radius in pixels, and its colour with the
    // strength at its middle as alpha.
    vec4 disc0; vec4 disc1; vec4 disc2; vec4 disc3; vec4 disc4; vec4 disc5;
    vec4 colour0; vec4 colour1; vec4 colour2; vec4 colour3; vec4 colour4; vec4 colour5;
};

vec3 lay(vec3 under, vec2 p, vec4 disc, vec4 colour)
{
    float a = colour.a * clamp(1.0 - length(p - disc.xy) / disc.z, 0.0, 1.0);
    return additive > 0.5 ? under + colour.rgb * a : mix(under, colour.rgb, a);
}

void main()
{
    vec2 p = qt_TexCoord0 * size;
    vec3 c = ground.rgb;
    c = lay(c, p, disc0, colour0);
    c = lay(c, p, disc1, colour1);
    c = lay(c, p, disc2, colour2);
    c = lay(c, p, disc3, colour3);
    c = lay(c, p, disc4, colour4);
    c = lay(c, p, disc5, colour5);
    fragColor = vec4(min(c, vec3(1.0)), 1.0) * qt_Opacity;
}
