#pragma once

namespace engine
{

	// The scene that is active during Update owns this frame's click. Hold one of these while
	// updating a scene that only becomes active at the end of that frame, so its buttons and
	// mouse actions do not run the same press again. The button still counts as held.
	class ClickClaim
	{
		public:
			ClickClaim();
			~ClickClaim();

			ClickClaim(const ClickClaim&) = delete;
			ClickClaim& operator=(const ClickClaim&) = delete;
	};

} // namespace engine
