#include <raylib.h>
#include <raymath.h>

#define FPS 60
#define WIDTH 900
#define HEIGHT 600
#define SCREEN_MARGIN 50

#define NUM_OF_BOIDS 100
#define MAX_SPEED 200
#define MIN_SPEED 100
#define SEPERATION_RANGE 25
#define VISUAL_RANGE 40

static float dangerZone = 1;
static float turnFactor = 20;
static float alignmentFactor = 0.05;
static float centeringFactor = 0.1;

typedef struct {
  int index;
  Vector2 position;
  Vector2 velocity;
} Boid;
Boid boids[NUM_OF_BOIDS];

void BoidSeperation(Boid *boid) {
  Vector2 sepForce = {0, 0};
  for (int i = 0; i < NUM_OF_BOIDS; i++){
    if (Vector2Distance(boid->position, boids[i].position) < SEPERATION_RANGE) {
      sepForce.x += boid->position.x - boids[i].position.x;
      sepForce.y += boid->position.y - boids[i].position.y;
      }
    }
  boid->velocity.x += sepForce.x * dangerZone;
  boid->velocity.y += sepForce.y * dangerZone;
  }


void BoidAlignment(Boid *boid){
  int neighbourBoid = 0;
  Vector2 percievedVelocity = {0 ,0};
  for (int i = 0; i < NUM_OF_BOIDS; i++) {
    // If boid is in visual range make sure it isn't current boid
    if (Vector2Distance(boid->position, boids[i].position) < VISUAL_RANGE && i != boid->index){
      percievedVelocity.x += boids[i].velocity.x;
      percievedVelocity.y += boids[i].velocity.y;
      neighbourBoid++;
    }
  }
 // if Zero = no boids near
 if (neighbourBoid > 0) {
   percievedVelocity.x /= neighbourBoid;
   percievedVelocity.y /= neighbourBoid;
 }
 boid->velocity.x += (percievedVelocity.x - boid->velocity.x) * alignmentFactor;
 boid->velocity.y += (percievedVelocity.y - boid->velocity.y) * alignmentFactor;
}

void BoidCohesion(Boid *boid) {
  int neighbourBoid = 0;
  Vector2 percievedCenter = {0, 0};
  for (int i = 0; i < NUM_OF_BOIDS; i++) {
    if(Vector2Distance(boid->position, boids[i].position) < VISUAL_RANGE && i != boid->index){
      percievedCenter.x = boids[i].position.x;
      percievedCenter.y = boids[i].position.y;
      neighbourBoid++;
    }
  }
  if (neighbourBoid < 0) {
    percievedCenter.x /= neighbourBoid;
    percievedCenter.y /= neighbourBoid;
  }
  boid->velocity.x += (percievedCenter.x - boid->position.x) * centeringFactor;
  boid->velocity.y += (percievedCenter.x - boid->position.x) * centeringFactor;
}

void BoidAvoidEdge(Boid *boid){
  if (boid->position.x < SCREEN_MARGIN) {
    boid->velocity.x += turnFactor;
  }
  if (boid->position.x > WIDTH - SCREEN_MARGIN){
    boid->velocity.x -= turnFactor;
  }
  if (boid->position.y < SCREEN_MARGIN) {
    boid->velocity.y += turnFactor;
  }
  if (boid->position.y > HEIGHT - SCREEN_MARGIN){
    boid->velocity.y -= turnFactor;
  }
}

void BoidSpeedLimit(Boid *boid){
  float speed = sqrt(boid->velocity.x * boid->velocity.x + boid->velocity.y * boid->velocity.y);
  if (speed > MAX_SPEED) {
    boid->velocity.x = (boid->velocity.x/speed) * MAX_SPEED;
    boid->velocity.y = (boid->velocity.y/speed) * MAX_SPEED;
  }
  if (speed < MIN_SPEED) {
    boid->velocity.x = (boid->velocity.x/speed) * MIN_SPEED;
    boid->velocity.y = (boid->velocity.y/speed) * MIN_SPEED;
  }
}

void UpdateBoid() {
  for (int i = 0; i < NUM_OF_BOIDS; i++) {
    BoidSeperation(&boids[i]);
    BoidAlignment(&boids[i]);
    BoidCohesion(&boids[i]);
    BoidAvoidEdge(&boids[i]);
    BoidSpeedLimit(&boids[i]);

    boids[i].position.x += boids[i].velocity.x * GetFrameTime();
    boids[i].position.y += boids[i].velocity.y * GetFrameTime();
  }
}


void BoidDraw()
{
    for(int i = 0; i < NUM_OF_BOIDS; i++)
    {
        // Triangle rotation stuff
        const int halfHeight = 5;
        const int halfBase = 5;
        float rotation = atan2(boids[i].velocity.y, boids[i].velocity.x) + 1.57;
        Vector2 p1 = {cos(rotation) * (boids[i].position.x - boids[i].position.x) - sin(rotation) * (boids[i].position.y-halfHeight - boids[i].position.y) + boids[i].position.x,
                      sin(rotation) * (boids[i].position.x - boids[i].position.x) + cos(rotation) * (boids[i].position.y-halfHeight - boids[i].position.y) + boids[i].position.y};
        
        Vector2 p2 = {cos(rotation) * (boids[i].position.x-halfBase - boids[i].position.x) - sin(rotation) * (boids[i].position.y+halfHeight - boids[i].position.y) + boids[i].position.x,
                      sin(rotation) * (boids[i].position.x-halfBase - boids[i].position.x) + cos(rotation) * (boids[i].position.y+halfHeight - boids[i].position.y) + boids[i].position.y};

        Vector2 p3 = {cos(rotation) * (boids[i].position.x+halfBase - boids[i].position.x) - sin(rotation) * (boids[i].position.y+halfHeight - boids[i].position.y) + boids[i].position.x,
                      sin(rotation) * (boids[i].position.x+halfBase - boids[i].position.x) + cos(rotation) * (boids[i].position.y+halfHeight - boids[i].position.y) + boids[i].position.y};

        DrawTriangle(p1, p2, p3, GREEN);
    }
}
void InitBoid() {
  for (int i = 0; i < NUM_OF_BOIDS; i++) {
    boids[i].index = 1;
    boids[i].position.x = GetRandomValue(0, WIDTH);
    boids[i].position.y = GetRandomValue(0, HEIGHT);
    boids[i].velocity.x = GetRandomValue(-150, 150);
    boids[i].velocity.y = GetRandomValue(-150, 150);
  }
}

int main(void) {
  InitWindow(WIDTH, HEIGHT, "Boids Flock Simulation");

  InitBoid();
  SetTargetFPS(FPS);

  while (!WindowShouldClose()) {
    UpdateBoid();

    BeginDrawing();

    ClearBackground(BLACK);
    BoidDraw();
    EndDrawing();

  }
  CloseWindow();
  return 0;
}
