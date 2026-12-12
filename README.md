# N-Body Simulator

Been reeading the 3-body problem and decided to try to simulate how a system of
multiple bodies would behave in OpenGL.

The algorithm used to run this simulation runs in O(N), where N is the number of
bodies simulated. This, of course is due to the fact that each bodies interact
with each other.

One thing to no about this project is that I use Newtonian mechanics only, so
no general-relativity involved. 
