#version 440

// Matrix: columns of falling glyphs, a bright one at the head and the ones
// it leaves behind fading to green and then to black.
//
// The board draws a step every 55 ms onto a canvas it keeps: the head moves
// down a row, the old head is redrawn green, and the whole screen is laid
// over with black at 7.5%, so a glyph left n steps ago shows at 0.925^n.
// Here each column runs through the same cycle worked out from the time, so
// nothing has to be kept between frames: where the head is now, and for any
// row, how many steps ago the head passed it and which glyph it left.

layout(location = 0) in vec2 qt_TexCoord0;
layout(location = 0) out vec4 fragColor;

layout(std140, binding = 0) uniform buf {
    mat4 qt_Matrix;
    float qt_Opacity;
    vec2 size;
    float time;
    // The size of a glyph's cell in pixels.
    float cell;
    // Seconds per step.
    float stepTime;
    // How long, in steps, a column waits after leaving the screen, on
    // average: 28 on the board.
    float wait;
    // How many glyphs the atlas holds, in one row.
    float glyphs;
    vec4 headColour;
    vec4 trailColour;
};

layout(binding = 1) uniform sampler2D atlas;

uint pcg(uint v)
{
    uint state = v * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

float random(uint a, uint b)
{
    return float(pcg(a * 9781u + pcg(b))) / 4294967295.0;
}

void main()
{
    vec2 p = qt_TexCoord0 * size;
    float column = floor(p.x / cell);
    uint col = uint(column);
    float rows = ceil(size.y / cell);

    // Each column's cycle: down the screen, then a wait off it, at its own
    // offset, starting part way into a row as the board's columns do.
    float span = rows + 1.0 + floor(random(col, 1u) * wait * 2.0);
    float offset = random(col, 2u) * span;
    float lift = random(col, 3u);
    float steps = floor(time / stepTime);
    float run = steps + offset;
    float cycle = floor(run / span);
    float head = mod(run, span) - lift;

    // Rows from the top of the screen, in the column's own units.
    float y = p.y / cell;
    vec3 colour = vec3(0.0);
    // The run now, and the one before, whose glyphs may still be fading
    // near the foot of the screen.
    for (int back = 0; back < 2; ++back) {
        float h = head + float(back) * span;
        float m = floor(h - y) + 1.0;
        if (m < 0.0 || m > 60.0) {
            continue;
        }
        float top = h - m;
        // Which glyph the head left here: fixed for this run and row.
        uint seed = col * 131u + uint(cycle - float(back)) * 7919u + uint(max(top + lift + 1.0, 0.0));
        float glyph = floor(random(seed, 4u) * glyphs);
        vec2 inCell = vec2(fract(p.x / cell), y - top);
        if (inCell.y < 0.0 || inCell.y >= 1.0) {
            continue;
        }
        float ink = texture(atlas, vec2((glyph + inCell.x) / glyphs, inCell.y)).a;
        vec3 c = m < 0.5 ? headColour.rgb : trailColour.rgb * pow(0.925, m - 1.0);
        colour = max(colour, c * ink);
    }
    fragColor = vec4(colour, 1.0) * qt_Opacity;
}
