# BLACK VAULT — Visual & gameplay direction

## North star
A believable, explorable covert research-and-command facility concealed in a Saudi desert mountain. The player should believe the place was engineered, staffed and maintained. Every corridor, door, service route and room needs a practical reason to exist.

## Reference study and lessons
- **Grand Theft Auto V**: world-first planning, readable districts, coherent sightlines, memorable landmarks, and iterative walking/driving playtests. Rockstar's art direction discussion emphasizes blocking the world and testing how areas connect before polishing details. Source: https://www.gamesradar.com/games/grand-theft-auto/the-making-of-gta-5-how-the-gta-6-predecessor-helped-rockstar-pave-the-way-for-its-return-to-vice-city-with-jason-and-lucia/
- **Red Dead Redemption 2**: environmental storytelling, material wear, believable object placement and spaces that feel used rather than decorated randomly.
- **The Last of Us Part II**: grounded interior scale, layered lighting, readable navigation and authored detail.
- **Control**: monumental brutalist architecture, strong spatial identity and controlled visual contrast.
- **Metal Gear Solid V**: functional military-industrial spaces, surveillance logic, access hierarchy and readable equipment.
- **Unreal Engine 5**: use the First Person template as the controller baseline; evaluate Lumen against target hardware. Official docs: https://dev.epicgames.com/documentation/en-us/unreal-engine/first-person-template-in-unreal-engine and https://dev.epicgames.com/documentation/en-us/unreal-engine/lumen-technical-details-in-unreal-engine

## BLACK VAULT layout
1. Surface approach — Saudi plateau, distant mountain silhouette, service road, concealed blast door, discreet security camera and vehicle checkpoint.
2. Security — airlock, personnel screening, badge reader and two-stage glass vestibule.
3. Main operations spine — clear orientation, numbered sectors, ceiling service trays and emergency lighting.
4. Command wing — command floor, surveillance, communications, server suite and briefing room.
5. Research wing — controlled lab, equipment prep, observation, medical and clean storage.
6. Logistics wing — workshop, stores, generator access, vehicle garage and loading bay.
7. Vertical circulation — lift lobby, service elevator and protected stairwell; floors connect physically.
8. Living support — crew rest, dining, washrooms and lockers.

## Art direction rules
- Box geometry is temporary blockout, never final art.
- Every room gets a distinct footprint, ceiling height, lighting, acoustic character and purpose-specific equipment.
- Restrained palette: graphite structural metal, concrete, warm task lighting, controlled amber security accents, glass with visible thickness and reflections.
- No random neon, oversized floating UI or repeated copy-paste props.
- Doors need frames, tracks, sensors, access indicators, realistic travel and matching collision.
- Vehicles need a real mesh, cockpit, wheel geometry, suspension, brake lights, steering animation and tuned physics—not a cube with a camera.
- Add cable trays, vents, drainage, fire equipment, access panels and maintenance markings to sell scale and function.

## Production gates
A: controller and collision verified in Unreal Editor.
B: complete security entrance slice with lighting, materials, sound and doors.
C: connected operations wing and vertical lift.
D: drivable vehicle and garage.
E: full facility, surface approach, optimization and packaged build.

A gate is not complete until opened and play-tested in Unreal on target hardware. Repository commits alone are not proof of playability.