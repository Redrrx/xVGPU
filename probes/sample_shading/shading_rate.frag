// Read the position and sample mask for each shader run.
#version 450
layout(location=0) out vec4 result;
void main() { result=vec4(fract(gl_FragCoord.xy),float(gl_SampleMaskIn[0]),float(gl_FrontFacing)); }
