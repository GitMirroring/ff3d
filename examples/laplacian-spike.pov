/* The sphere surrounds the box in such a way that only one corner
still appears */

union{
	box {
		<-1,-1,-1>,<1,1,1>
	}
	sphere {
		<-1,-1,-1>,2
	}
	pigment {
		color rgb <1,0,0>
	}
}
