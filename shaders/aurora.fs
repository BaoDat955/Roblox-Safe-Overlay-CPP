#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform float time;
uniform vec2 resolution;
uniform vec4 accentA;
uniform vec4 accentB;
uniform float intensity;

float hash(vec2 point)
{
    return fract(
        sin(dot(
            point,
            vec2(127.1, 311.7))) *
        43758.5453123);
}

float noise(vec2 point)
{
    vec2 cell = floor(point);
    vec2 local = fract(point);

    local =
        local * local *
        (3.0 - 2.0 * local);

    float a = hash(cell);
    float b = hash(cell + vec2(1.0, 0.0));
    float c = hash(cell + vec2(0.0, 1.0));
    float d = hash(cell + vec2(1.0, 1.0));

    return mix(
        mix(a, b, local.x),
        mix(c, d, local.x),
        local.y);
}

float roundedAlpha(vec2 uv, float radius)
{
    vec2 point =
        abs(uv - 0.5) -
        vec2(0.5 - radius);

    float distanceToEdge =
        length(max(point, 0.0)) +
        min(max(point.x, point.y), 0.0) -
        radius;

    return 1.0 -
        smoothstep(
            -0.006,
            0.006,
            distanceToEdge);
}

void main()
{
    vec2 uv = fragTexCoord;
    vec2 point = uv - 0.5;

    point.x *= max(
        resolution.x /
        max(resolution.y, 1.0),
        1.0);

    float waveA =
        sin(
            point.x * 5.0 +
            time * 0.70 +
            sin(point.y * 7.0)) *
        0.5 + 0.5;

    float waveB =
        cos(
            point.y * 6.0 -
            time * 0.52 +
            sin(point.x * 4.0)) *
        0.5 + 0.5;

    float grain =
        noise(
            uv * 4.0 +
            vec2(
                time * 0.05,
                -time * 0.03));

    vec3 color = mix(
        accentA.rgb,
        accentB.rgb,
        clamp(
            waveA * 0.58 +
            waveB * 0.24 +
            grain * 0.18,
            0.0,
            1.0));

    float glow =
        exp(-length(
            point *
            vec2(0.8, 1.25)) * 2.2);

    color += glow * 0.09 * intensity;

    float alpha =
        roundedAlpha(uv, 0.055);

    alpha *=
        (0.54 + glow * 0.10) *
        intensity;

    finalColor = vec4(color, alpha);
}
