#version 330 core

in vec2 UV;

uniform sampler2D myTextureSampler;
uniform float alpha;

out vec4 color;

void main(){
    color = vec4(texture(myTextureSampler,UV).rgb, alpha);
}
