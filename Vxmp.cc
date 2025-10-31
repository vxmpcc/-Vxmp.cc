
--// å½¼Vxmp.cc
local plrs = game:GetService("Players")
local run = game:GetService("RunService")
local uis = game:GetService("UserInputService")

local lp = plrs.LocalPlayer
local gui = lp:WaitForChild("PlayerGui")
local cam = workspace.CurrentCamera

local locked = false
local tgt = nil
local savedKey = "vxmpv1"

local function alive(p)
	if not p.Character then return false end
	local h = p.Character:FindFirstChildOfClass("Humanoid")
	return h and h.Health>0
end

local function getClosest()
	local closest,dist
	local vp = cam.ViewportSize
	local mid = Vector2.new(vp.X/2,vp.Y/2)
	for _,p in pairs(plrs:GetPlayers()) do
		if p~=lp and alive(p) then
			local hrp = p.Character and p.Character:FindFirstChild("HumanoidRootPart")
			if hrp then
				local pos,on = cam:WorldToViewportPoint(hrp.Position)
				if on then
					local m = (Vector2.new(pos.X,pos.Y)-mid).Magnitude
					if not dist or m<dist then
						dist = m
						closest = p
					end
				end
			end
		end
	end
	return closest
end

local function respawnTrack(p,lbl)
	p.CharacterAdded:Connect(function()
		if p==tgt and locked then
			lbl.Text = "Target: "..p.Name.." (respawned)"
		end
	end)
end

local function makeUI()
	local scr = Instance.new("ScreenGui",gui)
	scr.Name = "å½¼Vxmp_UI"
	scr.ResetOnSpawn = false

	local btn = Instance.new("TextButton",scr)
	btn.Size = UDim2.new(0,180,0,45)
	btn.BackgroundColor3 = Color3.fromRGB(25,25,25)
	btn.BorderColor3 = Color3.fromRGB(255,0,0) -- ðŸ”´ Red outline
	btn.BorderSizePixel = 3
	btn.Font = Enum.Font.GothamBlack
	btn.TextSize = 18
	btn.Text = "å½¼Vxmp.cc"
	btn.TextColor3 = Color3.fromRGB(255,0,0) -- ðŸ”´ Red text

	local save = getshared and getshared(savedKey)
	if save and typeof(save)=="UDim2" then
		btn.Position = save
	else
		btn.Position = UDim2.new(0,15,0,15)
	end

	local lbl = Instance.new("TextLabel",btn)
	lbl.AnchorPoint = Vector2.new(0,1)
	lbl.Position = UDim2.new(0,5,1,-3)
	lbl.Size = UDim2.new(1,-10,0,14)
	lbl.BackgroundTransparency = 1
	lbl.Font = Enum.Font.GothamMedium
	lbl.TextSize = 12
	lbl.TextColor3 = Color3.fromRGB(255,255,255) -- âšª White label
	lbl.Text = "No target"

	local dragging=false
	local dragStart,posStart
	local activeTouch=nil

	local function upd(i)
		local d = i.Position - dragStart
		btn.Position = UDim2.new(posStart.X.Scale,posStart.X.Offset+d.X,posStart.Y.Scale,posStart.Y.Offset+d.Y)
	end

	btn.InputBegan:Connect(function(i)
		if (i.UserInputType==Enum.UserInputType.Touch or i.UserInputType==Enum.UserInputType.MouseButton1) and not activeTouch then
			activeTouch = i
			dragging=true
			dragStart=i.Position
			posStart=btn.Position

			local move,stop
			move = uis.InputChanged:Connect(function(m)
				if dragging and (m==activeTouch) then
					upd(m)
				end
			end)

			stop = i.Changed:Connect(function()
				if i.UserInputState==Enum.UserInputState.End then
					dragging=false
					activeTouch=nil
					move:Disconnect()
					stop:Disconnect()
					if setshared then setshared(savedKey,btn.Position) end
				end
			end)
		end
	end)

	btn.MouseButton1Click:Connect(function()
		locked=not locked
		if locked then
			tgt=getClosest()
			if tgt then
				lbl.Text="Target: "..tgt.Name
				respawnTrack(tgt,lbl)
			else
				lbl.Text="No valid target"
			end
		else
			tgt=nil
			lbl.Text="No target"
		end
	end)

	run.RenderStepped:Connect(function()
		btn.TextColor3 = Color3.fromRGB(255,0,0) -- ðŸ”´ Keep text red
		lbl.TextColor3 = Color3.fromRGB(255,255,255) -- âšª Keep label white

		if locked and tgt and alive(tgt) then
			local prt=tgt.Character:FindFirstChild("HumanoidRootPart") or tgt.Character:FindFirstChild("Head")
			if prt then
				cam.CFrame=CFrame.new(cam.CFrame.Position,prt.Position)
			end
		end
	end)
end

makeUI()
