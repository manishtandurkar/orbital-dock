#version 330 core

in vec2 vUv;

uniform sampler2D uScene;
uniform sampler2D uBloom;
uniform float uExposure;
uniform float uBloomStrength;
uniform float uVignetteStrength;
uniform bool uVrDistortion;

out vec4 fragColor;

vec3 acesFilmic(vec3 color)
{
    const float a = 2.51;
    const float b = 0.03;
    const float c = 2.43;
    const float d = 0.59;
    const float e = 0.14;
    return clamp((color * (a * color + b)) / (color * (c * color + d) + e), 0.0, 1.0);
}

vec2 barrelDistort(vec2 eyeUv)
{
    vec2 p = eyeUv * 2.0 - 1.0;
    float r2 = dot(p, p);
    float scale = 1.0 + 0.18 * r2 + 0.06 * r2 * r2;
    return (p * scale) * 0.5 + 0.5;
}

void main()
{
    vec2 sampleUv = vUv;
    if (uVrDistortion) {
        float eyeOffset = vUv.x >= 0.5 ? 0.5 : 0.0;
        vec2 eyeUv = vec2((vUv.x - eyeOffset) * 2.0, vUv.y);
        vec2 distorted = barrelDistort(eyeUv);
        if (distorted.x < 0.0 || distorted.x > 1.0 || distorted.y < 0.0 || distorted.y > 1.0) {
            fragColor = vec4(0.0, 0.0, 0.0, 1.0);
            return;
        }
        sampleUv = vec2(distorted.x * 0.5 + eyeOffset, distorted.y);
    }

    vec3 hdr = texture(uScene, sampleUv).rgb + texture(uBloom, sampleUv).rgb * uBloomStrength;
    vec3 mapped = acesFilmic(hdr * uExposure);
    vec2 centred = sampleUv - 0.5;
    float vignette = 1.0 - dot(centred, centred) * uVignetteStrength;
    mapped *= clamp(vignette, 0.0, 1.0);
    fragColor = vec4(pow(mapped, vec3(1.0 / 2.2)), 1.0);
}
