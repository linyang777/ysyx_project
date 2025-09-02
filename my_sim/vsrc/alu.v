/*
说明：sw【7-4】代表A，sw【3：0】代表B；最高位均为符号位，0正1负；
led【3-0】为sum，led4为进位；
led——11为溢出标志；
led_15为大小标志，1代表A>B
*/
function reg[3:0]a_and_b(input [3:0]a,input [3:0]b);
	integer i;
	for(i=0;i<4;i++)
		a_and_b[i]=a[i]&b[i];
endfunction
////////////////////////
function reg[3:0]a_or_b(input [3:0]a,input [3:0]b);
	integer i;
	for(i=0;i<4;i++)
		a_or_b[i]=a[i] | b[i];
endfunction
////////////////////////
function reg[3:0]a_xor_b(input [3:0]a,input [3:0]b);
	integer i;
	for(i=0;i<4;i++)
		a_xor_b[i]=a[i]^b[i];
endfunction
////////////////////////
function reg[3:0]not_a(input [3:0]a);
	not_a = ~a;
endfunction
////////////////////////
function automatic reg[5:0]add(input [3:0]a,input [3:0]b);
	integer i;
	reg cin=0;
	reg cout;
	for(i=0;i<=3;i++)begin
		add[i]=a[i]^b[i];
		add[i]=add[i]^cin;
		cout=((a[i]&b[i]) | (a[i]&cin) | (b[i]&cin));
		cin=cout;
	end
	add[4]=cout;
	add[5]=(a[3]==b[3]&&a[3]!=add[3]);//判断是否溢出，即符号位是否发生变化
endfunction
//////////////////////////
function automatic reg[5:0]sub(input [3:0]a,input [3:0]b);
	reg [3:0]b_inv;
	b_inv=not_a(b)+1;
	sub=add(a,b_inv);
endfunction
function reg islarger(input [3:0]a,input [3:0]b);
	integer i;
	for(i=0;i<=3;i++)begin
		if(a[i]<b[i]) islarger=0;
		else if(a[i]==b[i]) islarger=islarger;
		else islarger=1;
	end
endfunction
////////////////////////////
function reg isequal(input [3:0]a,input [3:0]b);
	reg[3:0]temp;
	temp=a_xor_b(a,b);
	isequal=~(|temp);
endfunction
////////////////////////////////the top mudule
reg[5:0]result;
module alu(
		input [3:0]A,B,
		input [2:0]mode,
		output reg[3:0]s,
		output reg overflow,
		output reg c,
		output reg out
	  
	);
always@(A,B,mode)
	case(mode)
	3'b000:begin
		result=add(A,B);
		s=result[3:0];
		c=result[4];
		overflow=result[5];
		out=0;
		end
	3'b001:begin
		result=sub(A,B);
		s=result[3:0];
		c=result[4];
		overflow=result[5];
		out=0;
		end
	3'b010:begin
		s=not_a(A);
		c=0;
		overflow=0;
		out=0;
		end
	3'b011:begin
		s=a_and_b(A,B);
		c=0;
		overflow=0;
		out=0;
		end
	3'b100:begin
		s=a_or_b(A,B);
		c=0;
		overflow=0;
		out=0;
		end
	3'b101:begin
		s=a_xor_b(A,B);
		c=0;
		overflow=0;
		out=0;
		end
	3'b110:begin
		out=islarger(A,B);
		s=0;
		c=0;
		overflow=0;
		end
	3'b111:begin
		out=isequal(A,B);
		s=0;
		c=0;
		overflow=0;
		end
	default:begin s=0;overflow=0;c=0;out=0;end
	endcase
endmodule





		
		

		


