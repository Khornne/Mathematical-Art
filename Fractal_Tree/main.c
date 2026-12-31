#include <stdio.h>
#include <raylib.h>
#include <math.h>

#define WIDTH 900
#define HEIGHT 600

#define BRANCH_COLOUR GREEN
#define BRANCH_THICKNESS 10
#define BRANCH_ANGLE 20*DEG2RAD


void Branch(float x, float y, float length, float angle, float thickness) {

  // Stops tree growing
  if (length <= 1){
    return;
  }

  Vector2 start = {x, y};

  // Inital Tree 
  float x_end = x + sinf(angle) * length;
  float y_end = y - cosf(angle) * length;
  Vector2 end = {x_end, y_end};
  DrawLineEx(start, end, thickness, BRANCH_COLOUR);


  // New Tree Branches
  float new_length = length*0.7f;
  float new_right_angle = angle + BRANCH_ANGLE;
  float new_left_angle = angle - BRANCH_ANGLE;
  float new_thickness = thickness*0.7f;

  Branch(x_end, y_end, new_length, new_right_angle, new_thickness);
  Branch(x_end, y_end, new_length, new_left_angle, new_thickness);
}


int main(void) {

 InitWindow(WIDTH, HEIGHT, "Fractal Tree");

 SetTargetFPS(1);

 while(!WindowShouldClose()) {
   BeginDrawing();
   ClearBackground(BLACK);
   Branch(WIDTH/2, HEIGHT-10, 150, 0, BRANCH_THICKNESS);
   EndDrawing();
 }
  CloseWindow();
  return 0;
}
