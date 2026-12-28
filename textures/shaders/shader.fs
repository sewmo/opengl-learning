#version 330 core
out vec4 FragColor;
in vec3 vColor;
in vec2 vTexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;
uniform float transparencyFactor;

void main() 
{
    // FragColor = texture(ourTexture, vTexCoord) * vec4(vColor, 1.0);
    FragColor = mix(texture(texture1, vTexCoord), texture(texture2, vTexCoord), transparencyFactor);
}