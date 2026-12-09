#version 460 core

in vec3 i_VertexColor;
in vec3 i_Normal;
in vec2 i_UvCoord;

in vec3 i_FragPos;
in vec3 i_ViewPosition;

in vec3 i_VertexNormal;

out vec4 FragColor;

void main(){

  // Getting the color we should use in the fragment shader
  vec3 normalColor = vec3(i_Normal.x, i_Normal.y, i_Normal.z);

  FragColor = vec4(normalColor, 1.0);
}

