#version 330 core
uniform vec4 colDiffuse;
uniform vec4 color_lamp;
uniform vec2 iMouse;
uniform vec2 counter;
out vec4 fragColor;
void main() {
    float dis = distance(gl_FragCoord.xy, iMouse.xy);
    vec4 currentColor = colDiffuse;
    vec4 currentLampColor = color_lamp;
    vec3 lightColor = vec3(0.0);
    if(counter.x > 20 || counter.y > 20) lightColor = vec3(1.0, 0.0, 0.0);
    fragColor = vec4(currentColor.rgb * (vec3(0.1) + lightColor), 1.0);
}