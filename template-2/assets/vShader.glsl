#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in float aFreq;
uniform float uTime;
uniform float uOffset;
out vec4 vColor;
void main()
{
    gl_Position = vec4(aPos.x + uOffset, aPos.y, aPos.z, 1.0);
    vColor = vec4(aPos.x + uOffset, aPos.y, aPos.z, 1.0);
};

/*
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in float aFreq;
uniform float uTime;
uniform float uOffset;
out vec4 vColor;
void main()
{
    gl_Position = vec4(aPos.x + uOffset, aPos.y, aPos.z, 1.0);
    float p = aFreq;
    float c1 = 0.5 * (cos(uTime * p + 0.0) + 1.0);
    float c2 = 0.5 * (cos(uTime * p + 2.0 * 3.14159265 / 3.0) + 1.0);
    float c3 = 0.5 * (cos(uTime * p + 4.0 * 3.14159265 / 3.0) + 1.0);
    vColor = vec4(c1, c2, c3, 1.0);
};
*/