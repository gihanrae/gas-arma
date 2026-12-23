modded class SCR_CaptureArea
{
	[Attribute("60", UIWidgets.Slider, "Seconds a faction must hold majority before it captures the area.", params: "1 300 1", category: "CaptureAndHold")]
	protected float m_fCaptureDuration;

	[Attribute("1", UIWidgets.CheckBox, "If true, progress decays back to 0 when no faction holds majority. If false, progress just pauses.", category: "CaptureAndHold")]
	protected bool m_bDecayProgressWhenUncontested;

	//! Faction currently accumulating capture progress towards ownership (may differ from m_pOwnerFaction)
	protected Faction m_fCapturingFaction;

	//! Seconds accumulated towards capturing m_fCapturingFaction
	protected float m_fCaptureProgress;

	//------------------------------------------------------------------------------------------------
	//! 0..1 progress towards the next ownership flip — useful for a capture-bar HUD later
	float GetCaptureProgress01()
	{
		if (m_fCaptureDuration <= 0)
			return 0;

		return Math.Clamp(m_fCaptureProgress / m_fCaptureDuration, 0, 1);
	}

	//------------------------------------------------------------------------------------------------
	//! Faction currently in the process of capturing (not yet owner) or null if none.
	Faction GetCapturingFaction()
	{
		return m_fCapturingFaction;
	}

	//------------------------------------------------------------------------------------------------
	protected override event void OnFrame(IEntity owner, float timeSlice)
	{
		// NOTE: deliberately NOT calling super.OnFrame() —
		// we're replacing the instant-flip logic below, not adding to it.

		// Same dead-character cleanup the base class did
		foreach (Faction faction, array<SCR_ChimeraCharacter> characters : m_mOccupants)
		{
			for (int i = characters.Count() - 1; i >= 0; --i)
			{
				SCR_ChimeraCharacter occupant = characters[i];
				if (!occupant || occupant.GetCharacterController().IsDead())
					characters.Remove(i);
			}
		}

		// Only authority decides ownership
		if (!m_pRplComponent || !m_pRplComponent.IsMaster())
			return;

		Faction evaluatedFaction = EvaluateOwnerFaction();

		// Case 1: evaluated faction already owns the area — nothing to capture, clear any in-progress capture
		if (evaluatedFaction == m_pOwnerFaction)
		{
			m_fCapturingFaction = null;
			m_fCaptureProgress = 0;
			return;
		}

		// Case 2: nobody currently qualifies as an owner-candidate (area empty / no majority)
		if (!evaluatedFaction)
		{
			if (m_bDecayProgressWhenUncontested)
			{
				m_fCaptureProgress -= timeSlice;
				if (m_fCaptureProgress < 0)
					m_fCaptureProgress = 0;
			}
			return;
		}

		// Case 3: a different faction than current owner has majority — accumulate capture time
		if (evaluatedFaction != m_fCapturingFaction)
		{
			// Majority changed hands mid-capture — restart the timer for the new contender
			m_fCapturingFaction = evaluatedFaction;
			m_fCaptureProgress = 0;
		}

		m_fCaptureProgress += timeSlice;

		if (m_fCaptureProgress >= m_fCaptureDuration)
		{
			Faction previousOwner = m_pOwnerFaction;
			SetOwningFactionInternal(previousOwner, evaluatedFaction);
			SetOwningFactionInternalAuthority(previousOwner, evaluatedFaction);

			m_fCapturingFaction = null;
			m_fCaptureProgress = 0;
		}
	}
}