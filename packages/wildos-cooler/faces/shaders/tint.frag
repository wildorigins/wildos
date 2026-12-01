#version 440

// Paints whatever the source draws in a left to right blend from `from`
// to `to`, keeping the source's own coverage. The blend runs from `first`
// to `last`, given as shares of the item's width.
layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec4 from;
    vec4 to;
    float first;
    float last;
};

layout(binding = 1) uniform sampler2D source;

void main()
{
    float cover = texture(source, qt_TexCoord0).a;
    float f = clamp((qt_TexCoord0.x - first) / max(0.0001, last - first), 0.0, 1.0);
    vec4 c = mix(from, to, f);
    fragColor = vec4(c.rgb, 1.0) * c.a * cover * qt_Opacity;
}
