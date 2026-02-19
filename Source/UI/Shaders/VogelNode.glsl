#version 330 core

// Uniforms
uniform float uBloomIntensity;
uniform vec2 uResolution;

// Inputs from Vertex Shader
in vec4 vColor;
in float vSize;

// Output
out vec4 fragColor;

void main()
{
    // Calculate radial distance from center of the point (0.0 to 0.5)
    vec2 coord = gl_PointCoord - vec2(0.5);
    float dist = length(coord);

    // Discard pixels outside the circle
    if (dist > 0.5)
        discard;

    // Create a soft glow (Bloom)
    // 1.0 at center, falling off to 0.0 at edge
    float glow = 1.0 - (dist * 2.0);
    glow = pow(glow, 2.0); // Sharpen the falloff

    // Apply color and bloom intensity
    vec3 color = vColor.rgb * glow * uBloomIntensity;
    
    // Alpha fade at edges
    float alpha = vColor.a * glow;

    fragColor = vec4(color, alpha);
}
